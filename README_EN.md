# Math Solver

## Contents

- [Project Description](#description)
- [Features](#features)
- [Dependencies](#dependencies)
- [Connection Diagram](#scheme)
- [Installation](#installation)
- [Usage](#usage)
- [Controls](#control)

---

<a id="description"></a>
## Project Description

Math Solver is a portable calculator for solving quadratic equations, working with linear and quadratic functions, exponentiation, and square root extraction. The device is built around an RP2040 Zero microcontroller, features an SSD1306 OLED display, four buttons (up, down, OK, back), a 300 mAh lithium-ion battery, and a TP4056 charging module.

---

<a id="features"></a>
## Features

- Solving quadratic equations `ax^2 + bx + c = 0` with discriminant and root display.
- Generating value tables for linear functions, full quadratic functions, and simplified quadratic functions.
- Finding the vertex of a parabola for both types of quadratic functions.
- Checking whether a point belongs to the graph of a linear function.
- Computing x from y and vice versa for linear functions.
- For `y = ax^2`: finding x from a given y and vice versa.
- Raising an integer to an integer power.
- Extracting the square root of a non-negative number.

---

<a id="dependencies"></a>
## Dependencies

- [GyverOLED](https://github.com/GyverLibs/GyverOLED)
- [GyverButton](https://github.com/GyverLibs/GyverButton)
- Wire

---

<a id="scheme"></a>
## Connection Diagram

The connection diagram is available at this [link](https://github.com/DarkHolocron/MathSolver/tree/main/scheme/scheme.png)

---

<a id="installation"></a>
## Installation

### PlatformIO

1. Clone the repository
2. Open the project in VS Code with the PlatformIO extension
3. Upload the firmware by clicking upload or running the following in the terminal:
   ```bash
   pio run -t upload
   ```

### Arduino IDE

1. Copy the code from [src/main.cpp](https://github.com/DarkHolocron/MathSolver/tree/main/src/main.cpp) into a new sketch
2. Install the libraries from the [Dependencies](#dependencies) section
3. In the board manager, install the package for RP2040 Zero
4. Select the Raspberry Pi RP2040 Zero board and upload the sketch

### Uploading via UF2 File

A ready-made firmware.uf2 file is located in the [bin](https://github.com/DarkHolocron/MathSolver/tree/main/bin) folder of the repository.

1. Hold down the BOOT button on the board and connect USB — the RPI-RP2 drive will appear
2. Copy firmware.uf2 to the root of this drive
3. The board will automatically reboot with the new firmware

---

<a id="usage"></a>
## Usage

After powering on, the display shows the main menu with five items:

**Quad** — solving quadratic equations. \
**Power** — exponentiation. \
**Sqrt** — square root extraction. \
**Linear** — working with linear functions. \
**Quadratic** — working with quadratic functions.

---

<a id="control"></a>
## Controls

The device is controlled by four buttons:

**Up** — navigate up through the menu / increase value by 1. \
**Down** — navigate down through the menu / decrease value by 1. \
**OK** — select item / confirm input / restart calculations. \
**Back** — return to the previous menu level.

When holding the Up or Down button, values change in steps of 5.


