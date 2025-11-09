# pip install pyserial
import sys, time
from datetime import datetime
import serial

PORT = "COM3"          # <-- change to your board's port (e.g., COM3, COM7)
BAUD = 115200          # must match platformio.ini monitor_speed
RESET_DELAY_S = 2.0    # Leonardo/Micro reset after serial open

def main():
    try:
        ser = serial.Serial(PORT, BAUD, timeout=2)
    except Exception as e:
        print(f"Failed to open {PORT}: {e}")
        sys.exit(1)

    # Give the MCU time to reset/enumerate (common on ATmega32U4 boards)
    time.sleep(RESET_DELAY_S)

    now = datetime.now()
    payload = f"TIME={now:%H:%M:%S}\n"  # matches MCU parser: TIME=HH:MM[:SS]
    try:
        # Clear any pending input, then write once
        ser.reset_input_buffer()
        ser.write(payload.encode("ascii"))
        ser.flush()
        print(f"Sent: {payload.strip()} to {PORT}")
    except Exception as e:
        print(f"Write failed: {e}")
        sys.exit(1)
    finally:
        ser.close()

if __name__ == "__main__":
    main()