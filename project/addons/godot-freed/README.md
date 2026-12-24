# Godot-FreeD

Receive and send FreeD D1 tracking data in Godot 4.3 and later.

## Nodes

- **FreeDReceiver**: listens on a UDP port (and an optional redundant port) and drives the cameras placed under it.
- **FreeDCamera**: a Camera3D that follows one FreeD Camera ID. Place it under a FreeDReceiver.
- **FreeDSender**: sends FreeD packets from a pose or from a Camera3D.
- **FreeDCodec**: encoding, decoding, and conversions, usable from scripts.

## Quick start

1. Add a **FreeDReceiver** to your scene. Keep Port at 40000 or set your own.
2. Add a **FreeDCamera** as a child of the FreeDReceiver. Set its Camera Id.
3. Enable **Current** on the camera to display it, then run the scene.
4. Point your tracking system at this computer, on the same port, with the same Camera ID.

The class reference is available in the editor help.

## Requirements

Godot 4.3 or later. Windows, macOS and Linux.

## License

MIT. See LICENSE.md. Third-party notices are in THIRD_PARTY_NOTICES.md.
