#pragma once
#include <godot_cpp/classes/camera3d.hpp>

#include "freed_core.h"

namespace godot {

// Caméra pilotée par le FreeD. À placer directement sous un FreeDReceiver : elle suit le Camera ID réglé ici.
class FreeDCamera : public Camera3D {
    GDCLASS(FreeDCamera, Camera3D)

    int camera_id_ = 1;
    double min_focal_ = 18.0;
    double max_focal_ = 100.0;
    double sensor_width_ = 36.0;
    bool has_pose_ = false;
    double focal_ = 35.0;
    int focus_ = 0;

protected:
    static void _bind_methods();

public:
    FreeDCamera() = default;

    int get_camera_id() const;
    void set_camera_id(int id);
    double get_min_focal_mm() const;
    void set_min_focal_mm(double v);
    double get_max_focal_mm() const;
    void set_max_focal_mm(double v);
    double get_sensor_width_mm() const;
    void set_sensor_width_mm(double v);

    bool get_has_pose() const;
    double get_focal_mm() const;
    int get_focus() const;

    // Appelé par le récepteur pour chaque paquet de ce Camera ID.
    void apply_packet(const freed::Packet &p);
};

} // namespace godot
