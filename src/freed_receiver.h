#pragma once
#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/classes/packet_peer_udp.hpp>
#include <godot_cpp/variant/dictionary.hpp>
#include <godot_cpp/variant/string.hpp>

#include <cstdint>
#include <map>
#include <set>

#include "freed_core.h"

namespace godot {

// Récepteur FreeD avec entrée principale et entrée de redondance.
// Les FreeDCamera enfants reçoivent les poses de leur Camera ID, quelle que soit l'entrée qui les fournit.
class FreeDReceiver : public Node {
    GDCLASS(FreeDReceiver, Node)

    struct Input {
        String name;
        int port = 0;
        String address = "*";
        Ref<PacketPeerUDP> udp;
        bool listening = false;
        bool alive = false;
        bool ever_lost = false;
        uint64_t last_ms = 0;
        int64_t packets = 0;
        int64_t invalid = 0;
    };

    Input primary_;
    Input redundant_;
    int port_ = 40000;
    String bind_address_ = "*";
    int redundant_port_ = 0;            // 0 = redondance désactivée
    String redundant_address_ = "*";
    double source_timeout_ = 0.5;       // secondes sans paquet avant de déclarer l'entrée perdue
    bool auto_start_ = true;

    int64_t window_count_ = 0;
    double window_time_ = 0.0;
    double rate_hz_ = 0.0;

    std::map<int, freed::Packet> last_;

protected:
    static void _bind_methods();

public:
    FreeDReceiver() = default;
    ~FreeDReceiver() override;

    void _ready() override;
    void _process(double delta) override;
    void _exit_tree() override;

    // Ouvre l'entrée principale et, si configurée, la redondance. Retourne un code Error (0 = OK).
    int start();
    void stop();
    bool is_listening() const;

    int get_port() const;
    void set_port(int p);
    String get_bind_address() const;
    void set_bind_address(const String &a);
    int get_redundant_port() const;
    void set_redundant_port(int p);
    String get_redundant_address() const;
    void set_redundant_address(const String &a);
    double get_source_timeout() const;
    void set_source_timeout(double s);
    bool get_auto_start() const;
    void set_auto_start(bool v);

    // Compteurs et état par entrée : "principal" ou "redondance".
    bool is_source_alive(const String &source) const;
    int64_t get_source_packet_count(const String &source) const;
    int64_t get_source_invalid_count(const String &source) const;
    double get_source_age_ms(const String &source) const;

    int64_t get_packet_count() const;
    double get_rate_hz() const;

    // Dernier paquet reçu pour un Camera ID (dictionnaire vide si aucun).
    Dictionary get_pose(int camera_id) const;

private:
    Input *find_input(const String &source);
    const Input *find_input(const String &source) const;
    int open_input(Input &in, const String &name, int port, const String &address);
    void close_input(Input &in);
    void drain(Input &in, uint64_t now, std::set<int> &updated);
    void check_alive(Input &in, uint64_t now);
    Dictionary pose_dict(const freed::Packet &p) const;
};

} // namespace godot
