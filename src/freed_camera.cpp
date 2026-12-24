#include "freed_camera.h"

#include <godot_cpp/variant/basis.hpp>
#include <godot_cpp/variant/transform3d.hpp>

using namespace godot;

void FreeDCamera::_bind_methods() {
    ClassDB::bind_method(D_METHOD("get_camera_id"), &FreeDCamera::get_camera_id);
    ClassDB::bind_method(D_METHOD("set_camera_id", "id"), &FreeDCamera::set_camera_id);
    ClassDB::bind_method(D_METHOD("get_min_focal_mm"), &FreeDCamera::get_min_focal_mm);
    ClassDB::bind_method(D_METHOD("set_min_focal_mm", "value"), &FreeDCamera::set_min_focal_mm);
    ClassDB::bind_method(D_METHOD("get_max_focal_mm"), &FreeDCamera::get_max_focal_mm);
    ClassDB::bind_method(D_METHOD("set_max_focal_mm", "value"), &FreeDCamera::set_max_focal_mm);
    ClassDB::bind_method(D_METHOD("get_sensor_width_mm"), &FreeDCamera::get_sensor_width_mm);
    ClassDB::bind_method(D_METHOD("set_sensor_width_mm", "value"), &FreeDCamera::set_sensor_width_mm);
    ClassDB::bind_method(D_METHOD("get_has_pose"), &FreeDCamera::get_has_pose);
    ClassDB::bind_method(D_METHOD("get_focal_mm"), &FreeDCamera::get_focal_mm);
    ClassDB::bind_method(D_METHOD("get_focus"), &FreeDCamera::get_focus);

    ADD_GROUP("FreeD", "");
    ADD_PROPERTY(PropertyInfo(Variant::INT, "camera_id", PROPERTY_HINT_RANGE, "0,255,1"), "set_camera_id", "get_camera_id");
    ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "min_focal_mm", PROPERTY_HINT_RANGE, "1,1000,0.1"), "set_min_focal_mm", "get_min_focal_mm");
    ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "max_focal_mm", PROPERTY_HINT_RANGE, "1,1000,0.1"), "set_max_focal_mm", "get_max_focal_mm");
    ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "sensor_width_mm", PROPERTY_HINT_RANGE, "1,100,0.01"), "set_sensor_width_mm", "get_sensor_width_mm");
}

int FreeDCamera::get_camera_id() const { return camera_id_; }
void FreeDCamera::set_camera_id(int id) { camera_id_ = id; }
double FreeDCamera::get_min_focal_mm() const { return min_focal_; }
void FreeDCamera::set_min_focal_mm(double v) { min_focal_ = v; }
double FreeDCamera::get_max_focal_mm() const { return max_focal_; }
void FreeDCamera::set_max_focal_mm(double v) { max_focal_ = v; }
double FreeDCamera::get_sensor_width_mm() const { return sensor_width_; }
void FreeDCamera::set_sensor_width_mm(double v) { sensor_width_ = v; }
bool FreeDCamera::get_has_pose() const { return has_pose_; }
double FreeDCamera::get_focal_mm() const { return focal_; }
int FreeDCamera::get_focus() const { return focus_; }

void FreeDCamera::apply_packet(const freed::Packet &p) {
    Vector3 pos, rot;
    freed::to_godot(p, pos, rot);
    const double deg = 3.14159265358979323846 / 180.0;
    Vector3 rad(static_cast<real_t>(rot.x * deg), static_cast<real_t>(rot.y * deg), static_cast<real_t>(rot.z * deg));
    set_global_transform(Transform3D(Basis::from_euler(rad), pos));
    set_keep_aspect_mode(Camera3D::KEEP_WIDTH); // champ de vision horizontal, comme la focale FreeD
    focal_ = freed::zoom_to_focal(p.zoom, min_focal_, max_focal_);
    set_fov(freed::horizontal_fov_deg(focal_, sensor_width_));
    focus_ = p.focus;
    has_pose_ = true;
}
