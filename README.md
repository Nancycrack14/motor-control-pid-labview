# Motor Speed Control – PID in LabVIEW + Arduino Firmware

Closed-loop speed control of a DC/brushless motor:

- **LabVIEW** runs the PID controller and the operator HMI on a PC.
- An **Arduino** acts as the I/O bridge: it reads speed feedback and applies the PWM command.
- More Arduino sketches cover open-loop testing of a brushless motor with an ESC, a quadrature encoder, an RC receiver and an OLED display.

Coursework for *Control Systems* (system identification + PID tuning) at Universidad de Monterrey (UDEM), 2025.

<p align="center">
  <img src="assets/step_500_to_1000.png" width="80%" alt="Closed-loop step response 500 to 1000 RPM">
</p>

## Results

These metrics come from the logged experiments by running [`analysis/step_response.py`](analysis/step_response.py) on the CSV logs in [`data/`](data).

| Experiment | Rise time (10–90 %) | Overshoot | Settling time (±5 %) | Steady-state error |
|---|---|---|---|---|
| Closed-loop test, setpoint step 500 → 1000 RPM (Sep 2025) | 79 ms | 18 % | 0.40 s | ≈ 7 RPM (0.7 %) |
| Tuned PID, speed change 2000 → 1000 RPM (Nov 2025) | 0.34 s | 8 % | **0.90 s** | ≈ 5 RPM (**0.5 %**) |

The tuned controller trades some speed for a lot less overshoot:

<p align="center"><img src="assets/step_2000_to_1000.png" width="70%" alt="Speed change 2000 to 1000 RPM"></p>

## System architecture

```mermaid
flowchart LR
    subgraph PC["PC · LabVIEW"]
        HMI["HMI front panel<br/>setpoint · plots · logging"] --> PID["PID controller"]
    end
    PID -- "1 byte: PWM duty (0–254)" --> MCU
    MCU -- "2 bytes: 10-bit ADC reading" --> PID
    subgraph MCU["Arduino · labview_serial_bridge"]
        direction TB
        ADC["A0: speed feedback"]
        PWM["D5: PWM output"]
    end
    PWM --> DRV["Motor driver"] --> M(("Motor"))
    M --> S["Speed sensor"] --> ADC
```

**Serial protocol** (9600 baud) in [`labview_serial_bridge.ino`](firmware/labview_serial_bridge/labview_serial_bridge.ino):

- LabVIEW sends `0xFF` → the Arduino answers with the 10-bit ADC value as two bytes, high byte first.
- Any other byte → the Arduino writes it straight to the PWM pin as the duty cycle.

Keeping the controller in LabVIEW makes tuning interactive. The Arduino stays a thin, deterministic I/O layer.

## Repository structure

```
firmware/
  labview_serial_bridge/   Arduino ↔ LabVIEW I/O bridge used in the PID experiments
  rc_speed_control_oled/   Brushless motor via ESC, driven by an RC receiver (dead-zone mapping),
                           RPM from a quadrature encoder shown on an SSD1306 OLED
  pot_speed_control_rpm/   ESC speed from a potentiometer + encoder RPM measurement
  pot_speed_control_basic/ Minimal potentiometer → ESC test
  esc_calibration/         One-time ESC throttle-range calibration
data/                      Logged step responses (time, setpoint, controller output, speed, |error|)
analysis/step_response.py  Plots + rise/overshoot/settling metrics
labview/                   LabVIEW VIs (see note below)
assets/                    Figures used in this README
```

## How to run

**Firmware**: open a sketch folder in the Arduino IDE, select the board (Arduino Uno/Nano) and upload.
`rc_speed_control_oled` needs the *Adafruit SSD1306* and *Adafruit GFX* libraries (Library Manager).

> ⚠️ When testing ESC sketches, remove the propeller or load and calibrate the ESC first with `esc_calibration`.

**Analysis**:

```bash
pip install -r requirements.txt
python analysis/step_response.py
```

## Tech stack

LabVIEW · Arduino (C++) · PID control · system identification · serial communication · Python (pandas, Matplotlib)

## License

[MIT](LICENSE)
