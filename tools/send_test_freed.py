#!/usr/bin/env python3
"""Émetteur FreeD de test (bibliothèque standard uniquement).
Envoie la caméra 1 (pan 90, tilt -11.31, X -45000 mm, Z 10000 mm, zoom 13587) à 50 Hz.
Usage : python3 tools/send_test_freed.py --port 40123 --seconds 6
"""
import argparse, socket, time


def encode(cam, pan, tilt, roll, x, y, z, zoom, focus):
    b = bytearray(29)
    b[0] = 0xD1
    b[1] = cam
    for i, (v, sc) in enumerate([(pan, 32768), (tilt, 32768), (roll, 32768), (x, 64), (y, 64), (z, 64)]):
        n = int(round(v * sc)) & 0xFFFFFF  # complément à deux sur 24 bits
        b[2 + 3 * i:5 + 3 * i] = n.to_bytes(3, 'big')
    b[20:23] = zoom.to_bytes(3, 'big')
    b[23:26] = focus.to_bytes(3, 'big')
    b[28] = (0x40 - sum(b[:28])) & 0xFF
    return bytes(b)


if __name__ == '__main__':
    ap = argparse.ArgumentParser()
    ap.add_argument('--host', default='127.0.0.1')
    ap.add_argument('--port', type=int, default=40123)
    ap.add_argument('--seconds', type=float, default=6)
    ap.add_argument('--hz', type=float, default=50)
    a = ap.parse_args()
    pkt = encode(1, 90.0, -11.31, 0.0, -45000.0, 0.0, 10000.0, 13587, 0)
    s = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    t0 = time.monotonic()
    n = 0
    while time.monotonic() - t0 < a.seconds:
        s.sendto(pkt, (a.host, a.port))
        n += 1
        time.sleep(1.0 / a.hz)
    print(f"{n} paquets envoyés vers {a.host}:{a.port}")
