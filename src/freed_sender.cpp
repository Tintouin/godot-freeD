#include "freed_sender.h"

#include <godot_cpp/classes/global_constants.hpp>

#include <godot_cpp/variant/string.hpp>
#include <godot_cpp/variant/variant.hpp>

using namespace godot;

void FreeDSender::_bind_methods() {
    ClassDB::bind_method(D_METHOD("set_destination", "ip", "port"), &FreeDSender::set_destination);
    ClassDB::bind_method(D_METHOD("get_destination_ip"), &FreeDSender::get_destination_ip);
    ClassDB::bind_method(D_METHOD("set_destination_ip", "ip"), &FreeDSender::set_destination_ip);
    ClassDB::bind_method(D_METHOD("get_destination_port"), &FreeDSender::get_destination_port);
    ClassDB::bind_method(D_METHOD("set_destination_port", "port"), &FreeDSender::set_destination_port);

    ClassDB::bind_method(D_METHOD("send_pose", "camera_id", "pose"), &FreeDSender::send_pose);
    ClassDB::bind_method(D_METHOD("send_godot", "camera_id", "position_m", "rotation_deg", "focal_mm", "min_focal_mm", "max_focal_mm", "focus"),
                         &FreeDSender::send_godot);
    ClassDB::bind_method(D_METHOD("send_camera", "camera", "camera_id", "min_focal_mm", "max_focal_mm", "sensor_width_mm", "focus"),
                         &FreeDSender::send_camera);
    ClassDB::bind_method(D_METHOD("send_raw", "packet"), &FreeDSender::send_raw);
    ClassDB::bind_method(D_METHOD("get_sent_count"), &FreeDSender::get_sent_count);
    ClassDB::bind_method(D_METHOD("get_error_count"), &FreeDSender::get_error_count);

    ADD_GROUP("Destination", "");
    ADD_PROPERTY(PropertyInfo(Variant::STRING, "destination_ip"), "set_destination_ip", "get_destination_ip");
    ADD_PROPERTY(PropertyInfo(Variant::INT, "destination_port"), "set_destination_port", "get_destination_port");
}

bool FreeDSender::ensure_socket() {
    if (udp_.is_valid()) {
        return true;
    }
    udp_.instantiate();
    return udp_->set_dest_address(ip_, port_) == static_cast<int>(Error::OK);
}

int FreeDSender::set_destination(const String &ip, int port) {
    ip_ = ip;
    port_ = port;
    udp_.unref();
    if (!ensure_socket()) {
        return static_cast<int>(Error::ERR_CANT_RESOLVE);
    }
    return static_cast<int>(Error::OK);
}

String FreeDSender::get_destination_ip() const { return ip_; }
int FreeDSender::get_destination_port() const { return port_; }
void FreeDSender::set_destination_ip(const String &ip) { set_destination(ip, port_); }
void FreeDSender::set_destination_port(int port) { set_destination(ip_, port); }

bool FreeDSender::transmit(const PackedByteArray &buf) {
    if (buf.is_empty()) {
        errors_++;
        return false;
    }
    if (!ensure_socket() || udp_->put_packet(buf) != static_cast<int>(Error::OK)) {
        errors_++;
        return false;
    }
    sent_++;
    return true;
}

bool FreeDSender::send_pose(int camera_id, const Dictionary &pose) {
    freed::Packet p = freed::from_dict(pose);
    p.camera_id = camera_id;
    return transmit(freed::encode(p));
}

bool FreeDSender::send_godot(int camera_id, const Vector3 &position_m, const Vector3 &rotation_deg,
                             double focal_mm, double min_focal_mm, double max_focal_mm, int focus) {
    int zoom = freed::focal_to_zoom(focal_mm, min_focal_mm, max_focal_mm);
    freed::Packet p = freed::from_godot(camera_id, position_m, rotation_deg, zoom, focus);
    return transmit(freed::encode(p));
}

bool FreeDSender::send_camera(Camera3D *camera, int camera_id, double min_focal_mm, double max_focal_mm,
                              double sensor_width_mm, int focus) {
    if (camera == nullptr) {
        errors_++;
        return false;
    }
    Vector3 pos = camera->get_global_position();
    const double rad_to_deg = 180.0 / 3.14159265358979323846;
    Vector3 e = camera->get_global_transform().basis.get_euler();
    Vector3 rot(static_cast<real_t>(e.x * rad_to_deg), static_cast<real_t>(e.y * rad_to_deg), static_cast<real_t>(e.z * rad_to_deg));
    double focal = freed::focal_from_horizontal_fov(camera->get_fov(), sensor_width_mm);
    return send_godot(camera_id, pos, rot, focal, min_focal_mm, max_focal_mm, focus);
}

bool FreeDSender::send_raw(const PackedByteArray &packet) {
    return transmit(packet);
}

int64_t FreeDSender::get_sent_count() const { return sent_; }
int64_t FreeDSender::get_error_count() const { return errors_; }
