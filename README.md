# Breathe & Click: A Hands-Free Mouse for People with Paraplegia

A low-cost assistive device that gives full mouse control without using your hands. A **joystick** moves the cursor and an **air pressure sensor** turns breath puffs into clicks: one puff for a single click, two puffs for a double click.

Built during my embedded systems internship at the **National Centre for Artificial Intelligence and Robotics (NCAIR)**, Abuja, in 2025. **Tested with a real user and demoed.**

🎥 **Demo video:** [media/demo.mp4](media/demo.mp4)

## Why it matters

Eye-tracking and voice-control systems are expensive and can be unreliable in noisy or shared spaces. Breathe & Click uses cheap, widely available parts, and can be head-mounted or desk-mounted depending on the user's needs.

## How it works

```
Joystick (X/Y + button) ─┐
                         ├─► Arduino Uno ──serial──► Python script ──► Desktop cursor
Pressure sensor (HX710) ─┘     (reads sensors,          (moves the mouse,
                                classifies puffs)        sends clicks)
```

1. The **Arduino** reads the joystick axes and the 24-bit pressure sensor, classifies the pressure reading as a single or double puff, and sends the result over serial.
2. The **Python controller** reads each serial message and moves the cursor or clicks.

## Hardware

- Arduino Uno
- Analog joystick module
- 0–40 kPa air pressure sensor (HX710 interface)
- Tube or mouthpiece for the sensor, jumper wires, USB cable

## Run it

1. Upload `arduino/pressurexmouse_controller/pressurexmouse_controller.ino` to the Arduino using the Arduino IDE.
2. Install the Python packages:
   ```bash
   pip install -r python/requirements.txt
   ```
3. Set the serial port in `python/mouse_controller.py` (for example `COM5` on Windows or `/dev/ttyUSB0` on Linux), then run:
   ```bash
   python python/mouse_controller.py
   ```

## Challenges

Early versions had a noticeable delay between the joystick and the cursor. I reduced it by tuning sensor sensitivity and refining the serial communication between the Arduino and Python.

## Project files

| Folder | Contents |
|---|---|
| `arduino/` | Arduino sketch for the sensors |
| `python/` | Desktop mouse controller |
| `docs/` | Project documentation (PDF) and presentation slides |
| `media/` | Demo video |

---

**Author:** Umar Sani Mohammed · [LinkedIn](https://www.linkedin.com/in/umar-mohammed-sani-032497311) · [GitHub](https://github.com/Umvr873)
