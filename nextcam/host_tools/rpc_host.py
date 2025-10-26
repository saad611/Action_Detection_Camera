#!/usr/bin/env python3
import sys, serial, time
ser = serial.Serial(sys.argv[1], int(sys.argv[2]) if len(sys.argv)>2 else 115200, timeout=1)
def send(cmd, payload=b""):
    frame = bytes([0x5A, cmd, len(payload)]) + payload
    crc = 0
    for b in frame[1:]: crc ^= b
    ser.write(frame + bytes([crc]))
def recv():
    while ser.read(1)!=b'\x5A': pass
    cmd=ser.read(1)[0]; ln=ser.read(1)[0]; pl=ser.read(ln); crc=ser.read(1)[0]
    return cmd,pl
send(1); print("PING ->", recv())
send(2, b"\x01"); time.sleep(0.1)
send(3); print("STATS ->", recv())
