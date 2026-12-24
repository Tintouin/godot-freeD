#include "freed_receiver.h"

#include <godot_cpp/classes/camera3d.hpp>
#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/classes/global_constants.hpp>
#include <godot_cpp/classes/time.hpp>
#include <godot_cpp/variant/utility_functions.hpp>

#include "freed_camera.h"

using namespace godot;

void FreeDReceiver::_bind_methods() {
    ClassDB::bind_method(D_METHOD("start"), &FreeDReceiver::start);
    ClassDB::bind_method(D_METHOD("stop"), &FreeDReceiver::stop);
    ClassDB::bind_method(D_METHOD("is_listening"), &FreeDReceiver::is_listening);

    ClassDB::bind_method(D_METHOD("set_port", "port"), &FreeDReceiver::set_port);
    ClassDB::bind_method(D_METHOD("get_port"), &FreeDReceiver::get_port);
    ClassDB::bind_method(D_METHOD("set_bind_address", "address"), &FreeDReceiver::set_bind_address);
    ClassDB::bind_method(D_METHOD("get_bind_address"), &FreeDReceiver::get_bind_address);
    ClassDB::bind_method(D_METHOD("set_redundant_port", "port"), &FreeDReceiver::set_redundant_port);
    ClassDB::bind_method(D_METHOD("get_redundant_port"), &FreeDReceiver::get_redundant_port);
    ClassDB::bind_method(D_METHOD("set_redundant_address", "address"), &FreeDReceiver::set_redundant_address);
    ClassDB::bind_method(D_METHOD("get_redundant_address"), &FreeDReceiver::get_redundant_address);
    ClassDB::bind_method(D_METHOD("set_source_timeout", "seconds"), &FreeDReceiver::set_source_timeout);
    ClassDB::bind_method(D_METHOD("get_source_timeout"), &FreeDReceiver::get_source_timeout);
    ClassDB::bind_method(D_METHOD("set_auto_start", "enabled"), &FreeDReceiver::set_auto_start);
    ClassDB::bind_method(D_METHOD("get_auto_start"), &FreeDReceiver::get_auto_start);

    ClassDB::bind_method(D_METHOD("is_source_alive", "source"), &FreeDReceiver::is_source_alive);
    ClassDB::bind_method(D_METHOD("get_source_packet_count", "source"), &FreeDReceiver::get_source_packet_count);
    ClassDB::bind_method(D_METHOD("get_source_invalid_count", "source"), &FreeDReceiver::get_source_invalid_count);
    ClassDB::bind_method(D_METHOD("get_source_age_ms", "source"), &FreeDReceiver::get_source_age_ms);
    ClassDB::bind_method(D_METHOD("get_packet_count"), &FreeDReceiver::get_packet_count);
    ClassDB::bind_method(D_METHOD("get_rate_hz"), &FreeDReceiver::get_rate_hz);
    ClassDB::bind_method(D_METHOD("get_pose", "camera_id"), &FreeDReceiver::get_pose);

    ADD_GROUP("Primary input", "");
    ADD_PROPERTY(PropertyInfo(Variant::INT, "port", PROPERTY_HINT_RANGE, "1,65535,1"), "set_port", "get_port");
    ADD_PROPERTY(PropertyInfo(Variant::STRING, "bind_address"), "set_bind_address", "get_bind_address");
    ADD_GROUP("Redundancy", "redundant_");
    ADD_PROPERTY(PropertyInfo(Variant::INT, "redundant_port", PROPERTY_HINT_RANGE, "0,65535,1"), "set_redundant_port", "get_redundant_port");
    ADD_PROPERTY(PropertyInfo(Variant::STRING, "redundant_address"), "set_redundant_address", "get_redundant_address");
    ADD_GROUP("Monitoring", "");
    ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "source_timeout", PROPERTY_HINT_RANGE, "0.05,10,0.05,suffix:s"), "set_source_timeout", "get_source_timeout");
    ADD_PROPERTY(PropertyInfo(Variant::BOOL, "auto_start"), "set_auto_start", "get_auto_start");

    ADD_SIGNAL(MethodInfo("pose_received", PropertyInfo(Variant::INT, "camera_id"), PropertyInfo(Variant::DICTIONARY, "pose")));
    ADD_SIGNAL(MethodInfo("source_lost", PropertyInfo(Variant::STRING, "source")));
    ADD_SIGNAL(MethodInfo("source_restored", PropertyInfo(Variant::STRING, "source")));
}

FreeDReceiver::~FreeDReceiver() {
    stop();
}

void FreeDReceiver::_ready() {
    set_process(true);
    // Deux caméras avec le même Camera ID : signalé, mais les deux suivent le flux.
    std::map<int, int> count;
    for (int i = 0; i < get_child_count(); i++) {
        FreeDCamera *cam = Object::cast_to<FreeDCamera>(get_child(i));
        if (cam && ++count[cam->get_camera_id()] == 2) {
            UtilityFunctions::push_warning(tr("FreeDReceiver {node}: several cameras use Camera ID {id}.")
                                               .replace("{node}", String(get_name()))
                                               .replace("{id}", String::num_int64(cam->get_camera_id())));
        }
    }
    if (auto_start_ && !Engine::get_singleton()->is_editor_hint()) {
        start();
    }
}

void FreeDReceiver::_exit_tree() {
    stop();
}

int FreeDReceiver::open_input(Input &in, const String &name, int port, const String &address) {
    close_input(in);
    in.name = name;
    in.port = port;
    in.address = address.is_empty() ? String::utf8("*") : address;
    in.udp.instantiate();
    int err = in.udp->bind(port, in.address);
    if (err != static_cast<int>(Error::OK)) {
        in.udp.unref();
        UtilityFunctions::push_error(tr("FreeDReceiver ({input}): cannot listen on port {port} (error {error}). Another program may already be using this port.")
                                         .replace("{input}", name)
                                         .replace("{port}", String::num_int64(port))
                                         .replace("{error}", String::num_int64(err)));
        return err;
    }
    in.listening = true;
    return static_cast<int>(Error::OK);
}

void FreeDReceiver::close_input(Input &in) {
    if (in.udp.is_valid()) {
        in.udp->close();
    }
    in.udp.unref();
    in.listening = false;
    in.alive = false;
}

int FreeDReceiver::start() {
    stop();
    int err = open_input(primary_, String::utf8("primary"), port_, bind_address_);
    if (redundant_port_ > 0) {
        if (redundant_port_ == port_ && redundant_address_ == bind_address_) {
            UtilityFunctions::push_error(tr("FreeDReceiver: redundancy uses the same port and address as the primary input."));
        } else {
            open_input(redundant_, String::utf8("redundant"), redundant_port_, redundant_address_);
        }
    }
    return err;
}

void FreeDReceiver::stop() {
    close_input(primary_);
    close_input(redundant_);
}

bool FreeDReceiver::is_listening() const { return primary_.listening; }
int FreeDReceiver::get_port() const { return port_; }
void FreeDReceiver::set_port(int p) { port_ = p; }
String FreeDReceiver::get_bind_address() const { return bind_address_; }
void FreeDReceiver::set_bind_address(const String &a) { bind_address_ = a; }
int FreeDReceiver::get_redundant_port() const { return redundant_port_; }
void FreeDReceiver::set_redundant_port(int p) { redundant_port_ = p; }
String FreeDReceiver::get_redundant_address() const { return redundant_address_; }
void FreeDReceiver::set_redundant_address(const String &a) { redundant_address_ = a; }
double FreeDReceiver::get_source_timeout() const { return source_timeout_; }
void FreeDReceiver::set_source_timeout(double s) { source_timeout_ = s; }
bool FreeDReceiver::get_auto_start() const { return auto_start_; }
void FreeDReceiver::set_auto_start(bool v) { auto_start_ = v; }
int64_t FreeDReceiver::get_packet_count() const { return primary_.packets + redundant_.packets; }
double FreeDReceiver::get_rate_hz() const { return rate_hz_; }

FreeDReceiver::Input *FreeDReceiver::find_input(const String &source) {
    if (source == String::utf8("primary")) return &primary_;
    if (source == String::utf8("redundant")) return &redundant_;
    return nullptr;
}

const FreeDReceiver::Input *FreeDReceiver::find_input(const String &source) const {
    if (source == String::utf8("primary")) return &primary_;
    if (source == String::utf8("redundant")) return &redundant_;
    return nullptr;
}

bool FreeDReceiver::is_source_alive(const String &source) const {
    const Input *in = find_input(source);
    return in && in->alive;
}

int64_t FreeDReceiver::get_source_packet_count(const String &source) const {
    const Input *in = find_input(source);
    return in ? in->packets : 0;
}

int64_t FreeDReceiver::get_source_invalid_count(const String &source) const {
    const Input *in = find_input(source);
    return in ? in->invalid : 0;
}

double FreeDReceiver::get_source_age_ms(const String &source) const {
    const Input *in = find_input(source);
    if (!in || in->last_ms == 0) return -1.0;
    return static_cast<double>(Time::get_singleton()->get_ticks_msec() - in->last_ms);
}

Dictionary FreeDReceiver::get_pose(int camera_id) const {
    auto it = last_.find(camera_id);
    if (it == last_.end()) {
        return Dictionary();
    }
    return pose_dict(it->second);
}

Dictionary FreeDReceiver::pose_dict(const freed::Packet &p) const {
    Dictionary d = freed::to_dict(p);
    Vector3 pos, rot;
    freed::to_godot(p, pos, rot);
    d[String::utf8("position")] = pos;
    d[String::utf8("rotation_deg")] = rot;
    return d;
}

void FreeDReceiver::drain(Input &in, uint64_t now, std::set<int> &updated) {
    if (!in.listening) {
        return;
    }
    while (in.udp->get_available_packet_count() > 0) {
        PackedByteArray buf = in.udp->get_packet();
        freed::Packet p;
        if (!freed::decode(buf, p)) {
            in.invalid++;
            continue;
        }
        in.packets++;
        window_count_++;
        in.last_ms = now;
        if (!in.alive) {
            in.alive = true;
            if (in.ever_lost) {
                emit_signal("source_restored", in.name);
            }
        }
        last_[p.camera_id] = p;
        updated.insert(p.camera_id);
        emit_signal("pose_received", p.camera_id, pose_dict(p));
    }
}

void FreeDReceiver::check_alive(Input &in, uint64_t now) {
    if (!in.listening || !in.alive || in.last_ms == 0) {
        return;
    }
    if (static_cast<double>(now - in.last_ms) > source_timeout_ * 1000.0) {
        in.alive = false;
        in.ever_lost = true;
        emit_signal("source_lost", in.name);
    }
}

void FreeDReceiver::_process(double delta) {
    if (!primary_.listening && !redundant_.listening) {
        return;
    }
    uint64_t now = Time::get_singleton()->get_ticks_msec();
    std::set<int> updated;
    drain(primary_, now, updated);
    drain(redundant_, now, updated);
    check_alive(primary_, now);
    check_alive(redundant_, now);

    // Chaque caméra enfant reçoit la dernière pose de son Camera ID, une fois par image.
    for (int i = 0; i < get_child_count(); i++) {
        FreeDCamera *cam = Object::cast_to<FreeDCamera>(get_child(i));
        if (cam && updated.count(cam->get_camera_id()) > 0) {
            cam->apply_packet(last_[cam->get_camera_id()]);
        }
    }

    window_time_ += delta;
    if (window_time_ >= 1.0) {
        rate_hz_ = static_cast<double>(window_count_) / window_time_;
        window_count_ = 0;
        window_time_ = 0.0;
    }
}
