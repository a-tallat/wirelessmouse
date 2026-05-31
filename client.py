import socket
import random
import struct

sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
server = ("127.0.0.1", 9000)

def build_packet(x, y, l_clk, r_clk):
    # protocol_name (8 bytes)
    protocol = b"SLMCP" 

    # little-endian doubles
    x_bytes = struct.pack("<f", x)
    y_bytes = struct.pack("<f", y)

    # clicks
    right_click = r_clk
    left_click = l_clk

    return protocol + x_bytes + y_bytes + bytes([right_click, left_click])

def random_pos():
    for i in range(50):
        x = random.uniform(0, 1920)
        y = random.uniform(0, 1080)

        msg = build_packet(x, y)
        sock.sendto(msg, server)

        print(f"[{i}] sent x={x:.2f}, y={y:.2f}")



sock.sendto(build_packet(60, 500, 1, 0), server)
sock.sendto(build_packet(60, 500, 1, 0), server)
print("Done sending 50 packets")