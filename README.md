# Electrical Circuit Calculator (C++)

A menu-driven console application for introductory DC circuit calculations.

## Features
- Ohm's law: voltage, current, and resistance
- Electrical power using P = V × I
- Equivalent resistance for series and parallel resistor networks
- Basic Kirchhoff's Voltage Law (KVL) loop-balance check
- Input validation and exception handling

## Concepts demonstrated
C++ classes, encapsulation, static methods, `std::vector`, loops, functions, input validation, and exception handling.

## Requirements
- C++17-compatible compiler (GCC/MinGW recommended)

## Build and run (Windows PowerShell)
From this folder:

```powershell
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o circuit_calculator.exe
.\circuit_calculator.exe
```

If `g++` is not on PATH, use the full MSYS2 path:

```powershell
& "C:\msys64\ucrt64\bin\g++.exe" -std=c++17 -Wall -Wextra -pedantic main.cpp -o circuit_calculator.exe
.\circuit_calculator.exe
```

## Example calculations
- 2 A through 10 ohms gives 20 V.
- 10 V across 5 ohms gives 2 A.
- 10 ohms and 20 ohms in series gives 30 ohms.
- 10 ohms and 20 ohms in parallel gives approximately 6.667 ohms.

## Scope and assumptions
This project demonstrates basic ideal DC calculations. It is not a SPICE simulator and does not model AC, transient behavior, component tolerances, or real-world non-ideal effects. The KVL option checks the signed voltage values entered by the user; it does not derive them from a circuit schematic.
