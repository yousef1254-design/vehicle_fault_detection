# Vehicle Fault Detection and Logging System (VFDLS)

An embedded systems project implementing a **Vehicle Fault Detection and Logging System (VFDLS)** using **two ATmega32 microcontrollers** running at **8 MHz** communicating via **UART**, built with a **Layered Architecture**. The system continuously monitors vehicle subsystems in real time, detects abnormal conditions, logs Diagnostic Trouble Codes (DTCs) into an external **24C16 EEPROM** over **I2C**, and displays live data and stored faults on a **4x16 LCD** controlled via a **4x4 Keypad**.

## System Architecture & ECUs

- **HMI ECU (ATmega32 #1 @ 8 MHz):** Handles the driver interface using a **4x4 Keypad** and **4x16 LCD**, displays the main menu, sends commands over **UART** to the Control ECU, and shows live readings or scrolled fault codes.
  - **Layers:** Application Layer | HAL (`Keypad`, `LCD`) | MCAL (`GPIO`, `Timer`, `UART`).
- **Control ECU (ATmega32 #2 @ 8 MHz):** Acts as the core controller—reads sensors, controls window DC motors, detects faults, logs DTCs to external **24C16 EEPROM** via **I2C**, and reports data/faults to the HMI ECU over **UART**.
  - **Layers:** Application Layer | HAL (`Motor`, `LM35`, `EEPROM`, `Ultrasonic`) | MCAL (`GPIO`, `PWM`, `ADC`, `UART`, `I2C`).

## Subsystems, Faults & DTCs

- **Ultrasonic Sensor (Parking Aid):** Measures distance to nearby obstacles; logs DTC **`P001`** (`ACCIDENT_MIGHT_HAPPENED`) when distance is **< 10 cm**.
- **Engine Temperature Sensor (LM35 via ADC):** Monitors engine temperature; logs DTC **`P002`** (`ENGINE_HIGH_TEMPERATURE`) when temperature is **> 90°C**.
- **Car Windows (DC Motors):** Controls two windows with open/close pushbuttons and reports window states (`Open` / `Closed`) to the HMI ECU for LCD display.
- **External EEPROM (24C16 via I2C):** Permanently stores logged DTCs (`P001`, `P002`) so they remain saved even after a power reset.
- **UART Protocol & Main Menu:**
  - `1` — **Start Operation** (Start Monitoring)
  - `2` — **Display Values** (Live `Temp`, `Distance`, and window states in a 10-second cycle)
  - `3` — **Retrieve Faults** (Reads saved DTCs from EEPROM and scrolls them on the LCD)
  - `4` — **Stop Monitoring**

## Simulation & Tools
- **Microcontroller:** Dual **ATmega32** (`8 MHz`)
- **Language:** Embedded C
- **IDE & Simulation:** Eclipse IDE & Proteus

![Proteus Simulation Circuit](docs/proteus_circuit.png)

## How to Build & Run
1. Import the project(s) into **Eclipse IDE** using `.project` and `.cproject`.
2. Ensure the target microcontroller is set to **ATmega32** at **8 MHz** for both ECUs.
3. Build the firmware and load the generated binaries into both **ATmega32** microcontrollers in **Proteus**.
4. Run the simulation and interact via the **4x4 Keypad** and **4x16 LCD**.
