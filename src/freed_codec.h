#pragma once
#include <godot_cpp/classes/ref_counted.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/variant/dictionary.hpp>
#include <godot_cpp/variant/packed_byte_array.hpp>

namespace godot {

// Encodage / décodage FreeD D1 et conversions, utilisables depuis le GDScript.
class FreeDCodec : public RefCounted {
    GDCLASS(FreeDCodec, RefCounted)

protected:
    static void _bind_methods();

public:
    PackedByteArray encode(int camera_id, double pan, double tilt, double roll,
                           double x_mm, double y_mm, double z_mm, int zoom, int focus) const;
    Dictionary decode(const PackedByteArray &packet) const;
    Dictionary to_godot(const Dictionary &packet) const;
    double zoom_to_focal(int zoom, double min_focal_mm, double max_focal_mm) const;
    int focal_to_zoom(double focal_mm, double min_focal_mm, double max_focal_mm) const;
    double horizontal_fov(double focal_mm, double sensor_width_mm) const;
};

} // namespace godot
