#include "freed_codec.h"

#include "freed_core.h"

#include <godot_cpp/variant/string.hpp>
#include <godot_cpp/variant/variant.hpp>

using namespace godot;

void FreeDCodec::_bind_methods() {
    ClassDB::bind_method(D_METHOD("encode", "camera_id", "pan", "tilt", "roll", "x_mm", "y_mm", "z_mm", "zoom", "focus"),
                         &FreeDCodec::encode);
    ClassDB::bind_method(D_METHOD("decode", "packet"), &FreeDCodec::decode);
    ClassDB::bind_method(D_METHOD("to_godot", "packet"), &FreeDCodec::to_godot);
    ClassDB::bind_method(D_METHOD("zoom_to_focal", "zoom", "min_focal_mm", "max_focal_mm"), &FreeDCodec::zoom_to_focal);
    ClassDB::bind_method(D_METHOD("focal_to_zoom", "focal_mm", "min_focal_mm", "max_focal_mm"), &FreeDCodec::focal_to_zoom);
    ClassDB::bind_method(D_METHOD("horizontal_fov", "focal_mm", "sensor_width_mm"), &FreeDCodec::horizontal_fov);
}

PackedByteArray FreeDCodec::encode(int camera_id, double pan, double tilt, double roll,
                                   double x_mm, double y_mm, double z_mm, int zoom, int focus) const {
    freed::Packet p;
    p.camera_id = camera_id;
    p.pan = pan;
    p.tilt = tilt;
    p.roll = roll;
    p.x_mm = x_mm;
    p.y_mm = y_mm;
    p.z_mm = z_mm;
    p.zoom = zoom;
    p.focus = focus;
    return freed::encode(p);
}

Dictionary FreeDCodec::decode(const PackedByteArray &packet) const {
    freed::Packet p;
    if (!freed::decode(packet, p)) {
        return Dictionary();
    }
    return freed::to_dict(p);
}

Dictionary FreeDCodec::to_godot(const Dictionary &packet) const {
    freed::Packet p = freed::from_dict(packet);
    Vector3 pos, rot;
    freed::to_godot(p, pos, rot);
    Dictionary d;
    d[String("position")] = pos;
    d[String("rotation_deg")] = rot;
    return d;
}

double FreeDCodec::zoom_to_focal(int zoom, double min_focal_mm, double max_focal_mm) const {
    return freed::zoom_to_focal(zoom, min_focal_mm, max_focal_mm);
}

int FreeDCodec::focal_to_zoom(double focal_mm, double min_focal_mm, double max_focal_mm) const {
    return freed::focal_to_zoom(focal_mm, min_focal_mm, max_focal_mm);
}

double FreeDCodec::horizontal_fov(double focal_mm, double sensor_width_mm) const {
    return freed::horizontal_fov_deg(focal_mm, sensor_width_mm);
}
