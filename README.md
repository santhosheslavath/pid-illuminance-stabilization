# Closed-Loop PID Illuminance Stabilization System

An Arduino-based closed-loop illuminance regulator that stabilizes ambient light at a target setpoint of **40.00 lux** using an LDR sensor bridge, a discrete PID controller, and an N-channel MOSFET PWM LED driver.

---

## System Architecture

### Control Loop & Hardware
* **Microcontroller:** Arduino Uno (`ATmega328P`)
* **Light Sensor:** Light-Dependent Resistor (LDR) configured in a voltage divider for illuminance feedback
* **Actuator / Power Stage:** Low-side N-channel MOSFET (`IRF540N`) driving an LED load via PWM
* **Target Setpoint:** `40.00 lux`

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