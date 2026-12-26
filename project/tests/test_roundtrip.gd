## Aller-retour : FreeDSender envoie une Camera3D Godot, un FreeDReceiver la recrée dans sa FreeDCamera enfant.
##   godot --headless --path project -s res://tests/test_roundtrip.gd
extends SceneTree

var rx: FreeDReceiver
var tx: FreeDSender
var src: Camera3D
var dst: FreeDCamera
var fails := 0
var stage := 0
var started_ms := 0


func check(ok: bool, text: String) -> void:
    print(("OK    " if ok else "ECHEC ") + text)
    if not ok:
        fails += 1


func _initialize() -> void:
    var demo: Node = load("res://demo/demo.tscn").instantiate()
    check(demo.get_node("Receiver") is FreeDReceiver, "la scène de démo contient un FreeDReceiver")
    demo.free()

    rx = FreeDReceiver.new()
    rx.auto_start = false
    rx.bind_address = "127.0.0.1"
    rx.port = 40124
    dst = FreeDCamera.new()
    dst.name = "Dst"
    dst.camera_id = 5
    rx.add_child(dst)
    root.add_child(rx)
    check(rx.start() == 0, "récepteur sur 40124")

    tx = FreeDSender.new()
    root.add_child(tx)
    check(tx.set_destination("127.0.0.1", 40124) == 0, "émetteur vers 127.0.0.1:40124")

    src = Camera3D.new()
    src.keep_aspect = Camera3D.KEEP_WIDTH
    root.add_child(src)


func _process(_delta: float) -> bool:
    if stage == 0:
        # Les transformations globales ne se lisent que lorsque le nœud est dans l'arbre.
        if not src.is_inside_tree():
            return false
        src.global_position = Vector3(12.5, 3.2, -20.0)
        src.rotation_degrees = Vector3(-7.5, 35.0, 2.0)
        src.fov = FreeDCodec.new().horizontal_fov(50.0, 36.0)
        check(tx.send_camera(src, 5, 18.0, 100.0, 36.0, 0), "envoi de la caméra source (ID 5)")
        started_ms = Time.get_ticks_msec()
        stage = 1
    elif stage == 1 and Time.get_ticks_msec() - started_ms > 800:
        stage = 2
        _evaluate()
    return false


func _evaluate() -> void:
    check(rx.get_packet_count() > 0, "paquets reçus : %d" % rx.get_packet_count())
    check(dst.get_has_pose(), "la caméra ID 5 a reçu sa pose")
    check(dst.global_position.distance_to(src.global_position) < 0.001, "position identique")
    var fwd_src := -src.global_transform.basis.z
    var fwd_dst := -dst.global_transform.basis.z
    check(fwd_src.dot(fwd_dst) > 0.99999, "orientation identique")
    check(absf(dst.fov - src.fov) < 0.01, "champ de vision identique (%.3f / %.3f deg)" % [dst.fov, src.fov])
    check(absf(dst.get_focal_mm() - 50.0) < 0.05, "focale reçue : %.3f mm" % dst.get_focal_mm())
    print("---")
    print("RESULTAT : %s" % ("TOUT OK" if fails == 0 else "%d ECHEC(S)" % fails))
    rx.stop()
    quit(0 if fails == 0 else 1)
