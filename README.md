# UART-FS

**Serial communication from scratch with two Arduino Uno R3 boards.**

The transmitter (TX) sends `Hello World` one bit at a time. The receiver (RX) reads each bit on a clock edge, rebuilds the bytes, and prints the message in the Arduino Serial Monitor. Both sketches use standard Arduino functions and require no extra libraries.

[Wiring](#wiring) · [Quick start](#quick-start) · [Signal timing](#signal-timing) · [Troubleshooting](#troubleshooting)

> **Protocol note**  
> UART-FS uses a custom synchronous link between the boards. TX generates a separate clock, while standard UART is asynchronous. The receiver uses its hardware UART for the USB Serial Monitor.

## Wiring

You need two Arduino Uno R3 boards, two USB data cables, and three male-to-male jumper wires. Disconnect USB power before wiring. Power each board through its own USB cable and leave the 5V pins disconnected.

![Arduino wiring showing D3 to D3 for DATA, D2 to D2 for CLOCK, and GND to GND](images/wiring-diagram.png)

| Signal | Transmitter | Receiver | Purpose |
|---|---|---|---|
| DATA | D3 output | D3 input | Carries the current bit |
| CLOCK | D2 output | D2 input | Tells RX when to sample DATA |
| GND | GND | GND | Provides a common voltage reference |

TX and RX describe the boards' roles. The jumper wires use **D3 and D2**. Leave the Uno's RX and TX pins (D0 and D1) free for USB serial communication.

## Quick start

1. Connect both boards over USB. In the Arduino IDE, select **Arduino Uno**.
2. Open [receiver.ino](receiver/receiver.ino), select the receiver's port, and upload.
3. Open [transmitter.ino](transmitter/transmitter.ino), select the transmitter's port, and upload.
4. Switch back to the receiver's port and open **Serial Monitor** at **9600 baud**.

You should see a new line roughly once a second.

```text
Hello World
Hello World
Hello World
```

To send your own text, edit this line in the transmitter sketch and upload it again. Keep `\n` to print each message on a separate line.

```cpp
const char message[] = "Hello World\n";
```

## Signal timing

The first character, **H**, has ASCII value **72** (`0x48`). TX sends its eight bits from most significant to least significant. Follow the green dots from left to right to read `01001000`.

![Timing diagram for H showing eight rising clock edges and the corresponding DATA samples over 16 ms](images/timing-diagram.png)

1. TX sets DATA while CLOCK is low and waits about 1 ms.
2. TX raises CLOCK. RX detects the rising edge and samples DATA.
3. TX holds CLOCK high for about 1 ms, then lowers it for the next bit.
4. After eight samples, RX writes the assembled byte to the Serial Monitor.

Notice the last three zeros. DATA stays low, but three separate clock edges tell RX to record three bits.

| Parameter | Value |
|---|---|
| Bit period | About 2 ms |
| Transfer rate during a message | About 500 bits/s |
| Byte duration | About 16 ms |
| Pause between messages | 1 second |
| USB Serial Monitor | 9600 baud |

### How RX finds the first bit

RX waits for a gap of at least 20 ms between rising edges. The first edge after that gap starts a fresh byte. This lets RX recover at the next message if it powers on halfway through a transmission.

RX polls CLOCK in its main loop. Keep that loop free of delays so it can detect each edge. The link has no checksum or acknowledgement, so a missed edge can corrupt the rest of the current message.

## Troubleshooting

| Symptom | What to check |
|---|---|
| Blank monitor | Choose the receiver's port, wait two seconds, then check GND and D2. |
| Unreadable characters | Set the monitor to 9600 baud and verify the D3 connection. |
| Missing or shifted bits | Remove delays from the receiver loop. If you slowed TX down, keep the interval between rising edges below `GAP_MS` within a message. |
