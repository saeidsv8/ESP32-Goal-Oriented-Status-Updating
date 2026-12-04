import serial
import time

# Parameters
baudrate = 115200
duration = 60

# Serial connections
Tx = serial.Serial('COM3', baudrate, timeout=0)
Rx = serial.Serial('COM4', baudrate, timeout=0)

# Initialization
TxBuffer = b''
RxBuffer = b''

TxFile = open('Source.txt', 'w')
RxFile = open('Receiver.txt', 'w')

start = time.monotonic()

# Data collection
while time.monotonic() - start < duration:

    TxBuffer = TxBuffer + Tx.read_all()
    RxBuffer = RxBuffer + Rx.read_all()

    # Transmitter data
    while b'\n' in TxBuffer:
        line, TxBuffer = TxBuffer.split(b'\n', 1)
        data = line.decode(errors='replace').strip()

        if data.startswith('Slot:'):
            TxFile.write(data + '\n')
            print('Tx:', data)

    # Receiver data
    while b'\n' in RxBuffer:
        line, RxBuffer = RxBuffer.split(b'\n', 1)
        data = line.decode(errors='replace').strip()

        if data.startswith('Time slot:'):
            RxFile.write(data + '\n')
            print('Rx:', data)

    time.sleep(0.01)

# Closing files and connections
TxFile.close()
RxFile.close()

Tx.close()
Rx.close()

print('Data collection completed')
