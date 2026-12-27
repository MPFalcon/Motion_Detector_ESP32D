#!/usr/bin/env python3

import enum
import socket
import subprocess
import struct

HOST = "0.0.0.0"
PORT = 12345

class NotificationType(enum.IntEnum):
    MOTION_DETECTED = 1
    NO_MOTION = 2

def notify(message):
    subprocess.run([
        "notify-send",
        "Motion Sensor Alert",
        message
    ])

def handle_notification(notification_type):
    if notification_type == NotificationType.MOTION_DETECTED:
        notify("Motion detected!")
    elif notification_type == NotificationType.NO_MOTION:
        notify("No motion detected.")
    else:
        print(f"Unknown notification type: {notification_type}")

def main():
    sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    sock.bind((HOST, PORT))

    print(f"Listening for UDP messages on {HOST}:{PORT}...")

    try:
        while True:
            data, addr = sock.recvfrom(1)
            msg = struct.unpack("B", data)[0]
            try:
                notification_type = NotificationType(msg)
                handle_notification(notification_type)
                message = f"Received notification \"{notification_type.name}\" from {addr}"
            except ValueError:
                message = f"Received unknown notification type: {msg}"
            print(message)
    except KeyboardInterrupt:
        print("Exiting...")
    finally:
        sock.close()

if __name__ == "__main__":
    main()

# EOF
