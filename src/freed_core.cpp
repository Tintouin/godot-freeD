#include "freed_core.h"

#include <cmath>
#include <cstdint>
#include <cstring>

#include <godot_cpp/variant/string.hpp>
#include <godot_cpp/variant/variant.hpp>

using namespace godot;

namespace freed {

static constexpr double kPi = 3.14159265358979323846;

static bool fixed24(double v, double scale, int32_t &out) {
    if (!std::isfinite(v)) {
        return false;
    }
    double n = std::round(v * scale); // arrondi loin de zéro, comme la version Unreal
    if (n < -8388608.0 || n > 8388607.0) {
        return false;
    }
    out = static_cast<int32_t>(n);
    return true;
}

static void put24(uint8_t *b, int32_t v) {
    uint32_t u = static_cast<uint32_t>(v) & 0xFFFFFFu;
    b[0] = static_cast<uint8_t>((u >> 16) & 0xFF);
    b[1] = static_cast<uint8_t>((u >> 8) & 0xFF);
    b[2] = static_cast<uint8_t>(u & 0xFF);
}

static int32_t get_u24(const uint8_t *b) {
    return (static_cast<int32_t>(b[0]) << 16) | (static_cast<int32_t>(b[1]) << 8) | static_cast<int32_t>(b[2]);
}

static int32_t get_s24(const uint8_t *b) {
    int32_t v = get_u24(b);
    return (v & 0x800000) ? v - 0x1000000 : v;
}

PackedByteArray encode(const Packet &p) {
    PackedByteArray out;
    if (p.camera_id < 0 || p.camera_id > 255) {
        return out;
    }
    if (p.zoom < 0 || p.zoom > 0xFFFFFF || p.focus < 0 || p.focus > 0xFFFFFF) {
        return out;
    }
    int32_t v[6];
    if (!fixed24(p.pan, 32768.0, v[0]) || !fixed24(p.tilt, 32768.0, v[1]) || !fixed24(p.roll, 32768.0, v[2]) ||
        !fixed24(p.x_mm, 64.0, v[3]) || !fixed24(p.y_mm, 64.0, v[4]) || !fixed24(p.z_mm, 64.0, v[5])) {
        return out;
    }
    uint8_t b[29];
    std::memset(b, 0, sizeof(b));
    b[0] = 0xD1;
    b[1] = static_cast<uint8_t>(p.camera_id);
    for (int i = 0; i < 6; i++) {
        put24(b + 2 + 3 * i, v[i]);
    }
    put24(b + 20, p.zoom);
    put24(b + 23, p.focus);
    uint8_t c = 0x40;
    for (int i = 0; i < 28; i++) {
        c = static_cast<uint8_t>(c - b[i]);
    }
    b[28] = c;
    out.resize(29);
    for (int i = 0; i < 29; i++) {
        out[i] = b[i];
    }
    return out;
}

bool decode(const PackedByteArray &buf, Packet &p) {
    if (buf.size() != 29 || buf[0] != 0xD1) {
        return false;
    }
    unsigned total = 0;
    for (int i = 0; i < 29; i++) {
        total += buf[i];
    }
    if (total % 256 != 0x40) {
        return false;
    }
    const uint8_t *b = buf.ptr();
    p.camera_id = b[1];
    p.pan = get_s24(b + 2) / 32768.0;
    p.tilt = get_s24(b + 5) / 32768.0;
    p.roll = get_s24(b + 8) / 32768.0;
    p.x_mm = get_s24(b + 11) / 64.0;
    p.y_mm = get_s24(b + 14) / 64.0;
    p.z_mm = get_s24(b + 17) / 64.0;
    p.zoom = get_u24(b + 20);
    p.focus = get_u24(b + 23);
    return true;
}

Dictionary to_dict(const Packet &p) {
    Dictionary d;
    d[String("camera_id")] = p.camera_id;
    d[String("pan")] = p.pan;
    d[String("tilt")] = p.tilt;
    d[String("roll")] = p.roll;
    d[String("x_mm")] = p.x_mm;
    d[String("y_mm")] = p.y_mm;
    d[String("z_mm")] = p.z_mm;
    d[String("zoom")] = p.zoom;
    d[String("focus")] = p.focus;
    return d;
}

Packet from_dict(const Dictionary &d) {
    Packet p;
    p.camera_id = static_cast<int>(d.get(String("camera_id"), 1));
    p.pan = static_cast<double>(d.get(String("pan"), 0.0));
    p.tilt = static_cast<double>(d.get(String("tilt"), 0.0));
    p.roll = static_cast<double>(d.get(String("roll"), 0.0));
    p.x_mm = static_cast<double>(d.get(String("x_mm"), 0.0));
    p.y_mm = static_cast<double>(d.get(String("y_mm"), 0.0));
    p.z_mm = static_cast<double>(d.get(String("z_mm"), 0.0));
    p.zoom = static_cast<int>(d.get(String("zoom"), 0));
    p.focus = static_cast<int>(d.get(String("focus"), 0));
    return p;
}

void to_godot(const Packet &p, Vector3 &position_m, Vector3 &rotation_deg) {
    position_m = Vector3(static_cast<real_t>(p.x_mm / 1000.0),
                         static_cast<real_t>(p.z_mm / 1000.0),
                         static_cast<real_t>(-p.y_mm / 1000.0));
    rotation_deg = Vector3(static_cast<real_t>(p.tilt), static_cast<real_t>(-p.pan), static_cast<real_t>(-p.roll));
}

Packet from_godot(int camera_id, const Vector3 &position_m, const Vector3 &rotation_deg, int zoom, int focus) {
    Packet p;
    p.camera_id = camera_id;
    p.x_mm = position_m.x * 1000.0;
    p.y_mm = -position_m.z * 1000.0;
    p.z_mm = position_m.y * 1000.0;
    p.pan = -rotation_deg.y;
    p.tilt = rotation_deg.x;
    p.roll = -rotation_deg.z;
    p.zoom = zoom;
    p.focus = focus;
    return p;
}

double zoom_to_focal(int zoom, double min_focal_mm, double max_focal_mm) {
    double t = static_cast<double>(zoom) / 65535.0;
    return min_focal_mm + (max_focal_mm - min_focal_mm) * t;
}

int focal_to_zoom(double focal_mm, double min_focal_mm, double max_focal_mm) {
    double range = max_focal_mm - min_focal_mm;
    if (range <= 0.0) {
        return 0;
    }
    double t = (focal_mm - min_focal_mm) / range;
    if (t < 0.0) t = 0.0;
    if (t > 1.0) t = 1.0;
    return static_cast<int>(std::round(t * 65535.0));
}

double horizontal_fov_deg(double focal_mm, double sensor_width_mm) {
    return 2.0 * std::atan(sensor_width_mm / (2.0 * focal_mm)) * 180.0 / kPi;
}

double focal_from_horizontal_fov(double fov_deg, double sensor_width_mm) {
    return sensor_width_mm / (2.0 * std::tan(fov_deg * kPi / 360.0));
}

} // namespace freed
