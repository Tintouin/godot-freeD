## Entrée double : la redondance (port 40126) alimente la caméra, la perte de la redondance est signalée.
##   Lancer le test, puis tools/send_test_freed.py --port 40126 --seconds 2 quelques secondes après.
extends SceneTree

var rx: FreeDReceiver
var cam: FreeDCamera
var lost: Array = []
var restored: Array = []
var fails := 0
var started_ms := 0
var done := false


func check(ok: bool, text: String) -> void:
    print(("OK    " if ok else "ECHEC ") + text)
    if not ok:
        fails += 1


func _initialize() -> void:
    rx = FreeDReceiver.new()
    rx.auto_start = false
    rx.bind_address = "127.0.0.1"
    rx.port = 40125
    rx.redundant_port = 40126
    rx.redundant_address = "127.0.0.1"
    rx.source_timeout = 0.5
    cam = FreeDCamera.new()
    cam.name = "Cam"
    cam.camera_id = 1
    rx.add_child(cam)
    root.add_child(rx)
    rx.source_lost.connect(func(s: String) -> void: lost.append(s))
    rx.source_restored.connect(func(s: String) -> void: restored.append(s))
    check(rx.start() == 0, "entrées principale (40125) et redondance (40126) ouvertes")
    started_ms = Time.get_ticks_msec()


func _process(_delta: float) -> bool:
    if not done and Time.get_ticks_msec() - started_ms > 12000:
        done = true
        _evaluate()
    return false


func _evaluate() -> void:
    check(cam.get_has_pose(), "caméra alimentée par la redondance")
    check(rx.get_source_packet_count("redundant") > 30, "redondance : %d paquets" % rx.get_source_packet_count("redundant"))
    check(rx.get_source_packet_count("primary") == 0, "principale : aucun paquet (attendu)")
    check(lost == ["redundant"], "perte de la redondance signalée une fois : %s" % str(lost))
    check(restored.is_empty(), "aucune restauration sans nouveau paquet")
    print("---")
    print("RESULTAT : %s" % ("TOUT OK" if fails == 0 else "%d ECHEC(S)" % fails))
    rx.stop()
    quit(0 if fails == 0 else 1)
