## Demo: the receiver carries its cameras as children; no script is needed for the basic setup.
extends Node3D

@onready var receiver: FreeDReceiver = $Receiver


func _ready() -> void:
    receiver.source_lost.connect(func(s: String) -> void: push_warning(tr("FreeD: input lost ({source})").format({"source": s})))
    receiver.source_restored.connect(func(s: String) -> void: print(tr("FreeD: input restored ({source})").format({"source": s})))
