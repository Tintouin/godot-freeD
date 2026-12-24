# Godot Asset Store listing

Store text is in English (the store requires an English version). French and Spanish versions are provided as references.

## Asset name

Godot-FreeD

## Asset URL slug

godot-freed

## Asset type

Addon

## Summary (one line)

Receive and send FreeD D1 tracking data in Godot, with cameras driven by their own nodes and an optional redundant input.

Summary FR: Recevoir et envoyer le tracking FreeD D1 dans Godot, avec des caméras pilotées par leurs propres nœuds et une entrée de redondance.
Summary ES: Recibir y enviar tracking FreeD D1 en Godot, con cámaras controladas por sus propios nodos y una entrada de redundancia.

## Description

Godot-FreeD adds FreeD D1 support to Godot 4.3 and later. FreeD is a UDP protocol used by camera tracking systems to send the position, orientation, zoom and focus of a real camera.

Place a FreeDReceiver in your scene, then add one FreeDCamera per tracked camera under it. Each FreeDCamera follows the packets of its Camera ID and is positioned, oriented and given a field of view from the lens values of the tracking system. No script is required for the basic setup.

Features:
- FreeDReceiver: listens on a UDP port, with an optional redundant input fed by the same stream. Signals report when an input is lost or restored.
- FreeDCamera: a Camera3D driven by FreeD. Focal range and sensor width are set per camera.
- FreeDSender: sends packets from a pose, from Godot values, or from a Camera3D, for testing or for sending a virtual camera to another system.
- FreeDCodec: packet encoding, decoding and unit conversions, for scripts that need the raw values.
- Class reference available in the editor help.

Compatibility: Godot 4.3 or later, Windows, macOS and Linux. The addon is a GDExtension and contains compiled libraries for these platforms.

Français : Godot-FreeD ajoute la prise en charge du protocole FreeD D1 à Godot 4.3 et plus récent. Placez un FreeDReceiver dans la scène, puis une FreeDCamera par caméra trackée sous ce nœud : chaque caméra suit les paquets de son Camera ID, sans script.

Español: Godot-FreeD añade soporte del protocolo FreeD D1 a Godot 4.3 y posteriores. Coloque un FreeDReceiver en la escena y una FreeDCamera por cámara rastreada debajo de él: cada cámara sigue los paquetes de su Camera ID, sin scripts.

## Tags

freed, tracking, camera tracking, virtual studio, broadcast, udp, gdextension

Do not use the asset name as a tag.

## Links

- Repository: (your GitHub repository URL)
- Issues: (your GitHub repository URL)/issues
- License: MIT

## Thumbnail (16:9)

Use a real screenshot of the editor, showing the FreeDReceiver with a FreeDCamera child in the scene tree and the Inspector. Do not add features or results the addon does not produce.

## Icon (1:1)

`assets/icon.png` (256 × 256), or `assets/icon-512.png` for the sharper version.

## Version 1.0.0 changelog

See CHANGELOG.md.

## Submission checklist

- Version uploaded as a zip with the `addons/godot-freed/` folder at the root.
- License file inside the zip and at the repository root, with the copyright year and holder.
- README and license copied inside `addons/godot-freed/`.
- AI usage disclosure filled in (mandatory when AI was used).
