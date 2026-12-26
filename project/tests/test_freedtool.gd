## Tests de l'addon (exécution headless) :
##   godot --headless --path project -s res://tests/test_godot-freed.gd
## Un émetteur doit envoyer la caméra 1 vers 127.0.0.1:40123 (tools/send_test_freed.py --port 40123).
extends SceneTree

const PORT := 40123
const RECEIVE_SECONDS := 2.0

var fails := 0
var recv: FreeDReceiver
var cam: FreeDCamera
var started_ms := 0
var first_packet_ms := -1
var done := false


func check(ok: bool, text: String) -> void:
    print(("OK    " if ok else "ECHEC ") + text)
    if not ok:
        fails += 1


func _initialize() -> void:
    var codec := FreeDCodec.new()
    var pkt := codec.encode(1, 0, 0, 0, 0, 0, 0, 0, 0)
    check(pkt.size() == 29 and pkt[28] == 0x6E, "encodage nul : somme de contrôle 0x6E")
    pkt = codec.encode(7, 90, -45, 1, -5000, 1000, 1500, 65535, 123)
    check(pkt[2] == 0x2D and pkt[3] == 0 and pkt[4] == 0, "pan 90 deg = 2D 00 00")
    check(pkt[5] == 0xE9 and pkt[6] == 0x80 and pkt[7] == 0, "tilt -45 deg = E9 80 00")
    var d := codec.decode(pkt)
    check(d.size() > 0 and d.camera_id == 7 and absf(d.x_mm + 5000.0) < 0.02, "décodage : ID et X en mm")
    check(d.zoom == 65535 and d.focus == 123, "décodage : zoom et focus")
    check(codec.encode(0, 0, 0, 0, 131072, 0, 0, 0, 0).is_empty(), "X = +131 m hors plage : refusé")
    check(codec.encode(0, 0, 0, 0, -131072, 0, 0, 0, 0).size() == 29, "X = -131 m dans la plage")
    var g := codec.to_godot({"x_mm": -45000.0, "y_mm": 0.0, "z_mm": 10000.0, "pan": 90.0, "tilt": -11.31, "roll": 0.0})
    check(g.position.distance_to(Vector3(-45, 10, 0)) < 0.01, "conversion : position Godot (-45, 10, 0) m")
    check(absf(codec.zoom_to_focal(13587, 18, 100) - 35.0) < 0.01, "zoom 13587 = 35 mm")

    recv = FreeDReceiver.new()
    recv.auto_start = false
    recv.bind_address = "127.0.0.1"
    recv.port = PORT
    cam = FreeDCamera.new()
    cam.name = "Cam"
    cam.camera_id = 1
    recv.add_child(cam)
    root.add_child(recv)
    check(recv.start() == 0, "écoute du port %d" % PORT)
    check(recv.is_listening(), "entrée principale en écoute")
    started_ms = Time.get_ticks_msec()


func _process(_delta: float) -> bool:
    if done:
        return false
    if recv.get_packet_count() > 0 and first_packet_ms < 0:
        first_packet_ms = Time.get_ticks_msec()
    if first_packet_ms >= 0 and Time.get_ticks_msec() - first_packet_ms > RECEIVE_SECONDS * 1000.0:
        done = true
        _evaluate()
    elif first_packet_ms < 0 and Time.get_ticks_msec() - started_ms > 15000:
        done = true
        check(false, "aucun paquet reçu en 15 s : lancer tools/send_test_freed.py --port 40123")
        _finish()
    return false


func _evaluate() -> void:
    check(cam.get_has_pose(), "la caméra 1 a reçu sa pose")
    check(recv.get_packet_count() > 40, "cadence : %d paquets en %.1f s" % [recv.get_packet_count(), RECEIVE_SECONDS])
    check(recv.get_source_invalid_count("primary") == 0, "aucun paquet invalide")
    check(cam.global_position.distance_to(Vector3(-45, 10, 0)) < 0.05, "caméra placée à (-45, 10, 0) m, obtenu %s" % str(cam.global_position))
    var to_target := (Vector3(0, 1, 0) - cam.global_position).normalized()
    var forward := -cam.global_transform.basis.z
    check(forward.dot(to_target) > 0.999, "caméra orientée vers la cible")
    var expected_fov := FreeDCodec.new().horizontal_fov(35.0, 36.0)
    check(absf(cam.fov - expected_fov) < 0.05, "champ de vision piloté par le zoom (%.2f deg)" % cam.fov)
    _finish()


func _finish() -> void:
    print("---")
    print("RESULTAT : %s" % ("TOUT OK" if fails == 0 else "%d ECHEC(S)" % fails))
    recv.stop()
    quit(0 if fails == 0 else 1)
