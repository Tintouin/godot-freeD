# Godot-FreeD

Receive and send **FreeD D1** tracking data in Godot 4.3 and later. Drive Godot cameras from a tracking system, with optional redundant input.

![Godot-FreeD icon](assets/icon.png)

## Features

- **FreeDReceiver**: listens on a UDP port, with an optional redundant input. Emits `pose_received`, `source_lost` and `source_restored`.
- **FreeDCamera**: a `Camera3D` driven by the packets of its Camera ID, with lens and sensor settings.
- **FreeDSender**: sends FreeD packets from a pose, from Godot values, or from a `Camera3D`.
- **FreeDCodec**: encoding, decoding and conversions between FreeD and Godot space.
- Class reference in the editor help.

## Requirements

- Godot 4.3 or later
- Windows, macOS or Linux

## Installation

1. Download the latest archive from the [Releases](../../releases) page, or from the Godot Asset Store.
2. Copy the `addons/godot-freed` folder into the `addons` folder of your project.
3. Restart the Godot editor.

## Quick start

1. Add a **FreeDReceiver** to your scene. Keep its Port at `40000`, or set your own.
2. Add a **FreeDCamera** as a child of the FreeDReceiver. Set its Camera Id.
3. Enable **Current** on the camera to display it, then run the scene.
4. Point your tracking system at this computer, on the same port, with the same Camera ID.

Units: FreeD positions are in millimeters and angles in degrees. In Godot, positions are in meters.

## Building from source

Requirements: Python 3, SCons, and a C++ compiler (Visual Studio C++ build tools on Windows, Xcode command line tools on macOS, GCC or Clang on Linux).

```
git clone --recurse-submodules <this repository>
cd <this repository>
python -m pip install scons
python -m SCons platform=windows precision=single target=template_debug
python -m SCons platform=windows precision=single target=template_release
```

Replace `windows` with `linux` or `macos` for other platforms. Use `precision=single` to match the standard Godot editor.

## Tests

Test scripts are in `project/tests/`. They run headless with Godot 4.3, and the workflow runs them on each build.

## License

MIT. See [LICENSE.md](LICENSE.md). Third-party notices: [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).

## AI assistance disclosure

Parts of this project were written with the help of an AI model (Claude, Anthropic), under the direction and review of the author.
