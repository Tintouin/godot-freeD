# Changelog

All notable changes to Godot-FreeD are documented here. The project follows [Semantic Versioning](https://semver.org/).

## 1.0.0

First public release.

- `FreeDReceiver`: receives FreeD D1 packets over UDP, with a primary input and an optional redundant input. Emits `pose_received`, `source_lost` and `source_restored`.
- `FreeDCamera`: a `Camera3D` driven by the packets of its Camera ID. Lens and sensor settings per camera.
- `FreeDSender`: sends FreeD D1 packets from a pose dictionary, from Godot values, or from a `Camera3D`.
- `FreeDCodec`: encoding, decoding, and conversions between FreeD and Godot space.
- Class reference in the editor, in English.
- Runtime messages translated in English, French and Spanish (`project/translations/`).
- Requires Godot 4.3 or later.
