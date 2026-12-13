# Closed-Loop PID Illuminance Stabilization System

An Arduino-based closed-loop illuminance regulator designed to stabilize ambient light around a target setpoint of **40.00 lux** using a Light-Dependent Resistor (LDR) voltage divider, a discrete PID controller, and a low-side N-channel MOSFET (`IRF540N`) driving an LED load via Pulse-Width Modulation (PWM).

---

## System Overview & Control Loop

At each sampling step, the microcontroller reads the LDR sensing network, converts the measurement into an illuminance estimate in lux, computes the tracking error relative to the **40.00 lux** setpoint, and updates the PWM duty cycle driving the MOSFET stage.

### Hardware & Signal Chain
- **Microcontroller:** Arduino Uno (`ATmega328P`) running discrete-time PID control and serial telemetry logging.
- **Sensor Stage:** LDR configured in a voltage divider read through an analog input pin (`ADC`), calibrated to map sensor response to illuminance in lux.
- **Actuator / Power Stage:** Low-side N-channel MOSFET (`IRF540N`) switching an LED load via PWM.
- **Setpoint:** `40.00 lux`.

| Block Diagram | Circuit Schematic |
| :---: | :---: |
| ![Block Diagram](diagrams/block_diagram.png) | ![Circuit Diagram](diagrams/circuit_figure.png) |

---

## Repository Structure

```text
PID-illuminance-stabilization/
├── data/
│   ├── turnon_step_no_disturbance_40lux.csv   # Turn-on step response dataset (no external disturbance)
│   └── disturbance_recovery_40lux.csv       # External light disturbance rejection dataset
├── diagrams/
│   ├── block_diagram.png                    # Closed-loop control system block diagram
│   └── circuit_figure.png                   # Hardware circuit schematic
├── firmware/
│   └── final_pid_light/                     # Arduino PID control firmware (.ino)
├── plots/
│   ├── turnon_overview.png                  # Full turn-on response overview
│   ├── turnon_transient_zoom.png            # Zoomed turn-on transient metrics
│   ├── disturbance_overview.png             # Full disturbance rejection overview
│   └── disturbance_zoom.png                 # Zoomed disturbance recovery window
├── .gitignore
└── README.md
```

---

## Experimental Validation

Validation logs and plots cover two test scenarios around the **40.00 lux** target:

### 1. Turn-On Step Response (`data/turnon_step_no_disturbance_40lux.csv`)
Captures startup tracking behavior without external light disturbances—showing how quickly the loop rises toward `40.00 lux`, whether any overshoot occurs, how fast it settles, and how tightly it holds steady state.

| Turn-On Overview | Turn-On Transient Zoom |
| :---: | :---: |
| ![Turn-On Overview](plots/turnon_overview.png) | ![Turn-On Transient Zoom](plots/turnon_transient_zoom.png) |

### 2. Disturbance Rejection & Recovery (`data/disturbance_recovery_40lux.csv`)
Captures how the controller responds when an external light disturbance is introduced and removed, and how quickly it recovers back to `40.00 lux`.

| Disturbance Overview | Disturbance Recovery Zoom |
| :---: | :---: |
| ![Disturbance Overview](plots/disturbance_overview.png) | ![Disturbance Zoom](plots/disturbance_zoom.png) |

---

## Physical Constraints & Design Notes
- **Unidirectional Light Control:** The LED load can only **add** light, not subtract it. When ambient light is already above `40.00 lux`, the PWM output saturates at `0%` duty cycle until ambient illumination drops below the setpoint.
- **LDR Nonlinearity & Calibration:** LDR resistance responds nonlinearly to illumination and varies across individual devices, making calibration essential for accurate lux conversion.
- **Sampling & Quantization:** Discrete control timing, 10-bit ADC sampling, and 8-bit PWM resolution set practical limits on transient smoothness and steady-state ripple.

---

## Running the Firmware & Reproducing Logs

1. Wire the Arduino Uno, LDR divider, `IRF540N` MOSFET stage, and LED load according to `diagrams/circuit_figure.png`.
2. Open `firmware/final_pid_light/` in the Arduino IDE.
3. Select **Arduino Uno** and the appropriate serial port, then compile and upload the sketch.
4. Open the Serial Monitor or log serial output to CSV to inspect real-time lux readings, setpoint tracking, and PWM output alongside the reference logs in `data/`.