#pragma once
#include <godot_cpp/classes/camera3d.hpp>
#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/classes/packet_peer_udp.hpp>
#include <godot_cpp/variant/dictionary.hpp>
#include <godot_cpp/variant/packed_byte_array.hpp>
#include <godot_cpp/variant/string.hpp>

#include "freed_core.h"

namespace godot {

// Émetteur FreeD : envoie des paquets D1 vers une destination UDP (un récepteur, un logiciel de graphisme, Godot-FreeD...).
class FreeDSender : public Node {
    GDCLASS(FreeDSender, Node)

    Ref<PacketPeerUDP> udp_;
    String ip_ = "127.0.0.1";
    int port_ = 40000;
    int64_t sent_ = 0, errors_ = 0;

protected:
    static void _bind_methods();

public:
    FreeDSender() = default;

    // Retourne un code Error (0 = OK).
    int set_destination(const String &ip, int port);
    String get_destination_ip() const;
    int get_destination_port() const;
    void set_destination_ip(const String &ip);
    void set_destination_port(int port);

    // Envoie une pose au format FreeD brut (clés : pan, tilt, roll, x_mm, y_mm, z_mm, zoom, focus).
    bool send_pose(int camera_id, const Dictionary &pose);
    // Envoie une pose exprimée en Godot (position en mètres, rotation en degrés).
    bool send_godot(int camera_id, const Vector3 &position_m, const Vector3 &rotation_deg,
                    double focal_mm, double min_focal_mm, double max_focal_mm, int focus);
    // Envoie la pose d'une Camera3D (FOV horizontal, comme le FreeD).
    bool send_camera(Camera3D *camera, int camera_id, double min_focal_mm, double max_focal_mm,
                     double sensor_width_mm, int focus);
    // Envoie un paquet déjà encodé (29 octets).
    bool send_raw(const PackedByteArray &packet);

    int64_t get_sent_count() const;
    int64_t get_error_count() const;

private:
    bool ensure_socket();
    bool transmit(const PackedByteArray &buf);
};

} // namespace godot
