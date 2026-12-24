#pragma once
// Cœur FreeD D1 : encodage, décodage, conversion vers Godot. Sans dépendance à la classe Node.
#include <godot_cpp/variant/dictionary.hpp>
#include <godot_cpp/variant/string.hpp>
#include <godot_cpp/variant/variant.hpp>
#include <godot_cpp/variant/packed_byte_array.hpp>
#include <godot_cpp/variant/vector3.hpp>

namespace freed {

// Paquet FreeD D1 : angles en degrés, positions en millimètres.
// Repère FreeD : X droite, Y avant, Z haut.
struct Packet {
    int camera_id = 1;
    double pan = 0.0, tilt = 0.0, roll = 0.0;
    double x_mm = 0.0, y_mm = 0.0, z_mm = 0.0;
    int zoom = 0;   // 0..65535
    int focus = 0;  // 0..16777215 (valeur brute)
};

// Paquet de 29 octets. Retourne un tableau vide si une valeur est hors plage (paquet à abandonner).
godot::PackedByteArray encode(const Packet &p);
// Retourne false si la taille, l'en-tête (0xD1) ou la somme de contrôle sont incorrects.
bool decode(const godot::PackedByteArray &buf, Packet &out);

godot::Dictionary to_dict(const Packet &p);
Packet from_dict(const godot::Dictionary &d);

// FreeD -> Godot : position en mètres (X droite, Y haut, -Z avant), rotation en degrés (ordre YXZ).
void to_godot(const Packet &p, godot::Vector3 &position_m, godot::Vector3 &rotation_deg);
// Godot -> FreeD (inverse exacte de to_godot).
Packet from_godot(int camera_id, const godot::Vector3 &position_m, const godot::Vector3 &rotation_deg, int zoom, int focus);

double zoom_to_focal(int zoom, double min_focal_mm, double max_focal_mm);
int focal_to_zoom(double focal_mm, double min_focal_mm, double max_focal_mm);
// Champ de vision horizontal (degrés) pour une focale sur un capteur de largeur donnée.
double horizontal_fov_deg(double focal_mm, double sensor_width_mm);
double focal_from_horizontal_fov(double fov_deg, double sensor_width_mm);

} // namespace freed
