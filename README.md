# Excursion 2

## Course
EEL4837 - Programming for Electrical Engineers II  
Spring 2026

## Overview
This program implements a simple technology mapping tool for Boolean logic networks.

The tool:
1. Reads a Boolean netlist from `input.txt`
2. Parses the netlist into an internal tree like representation
3. Recursively computes the minimum implementation cost
4. Writes the final minimum cost to `output.txt`

The program supports the logic operations:
- `INPUT`
- `OUTPUT`
- `AND`
- `OR`
- `NOT`
- direct signal connection such as `F = t5`

The implementation uses an `unordered_map<string, Node>` to store all signals and their associated logic information, and it uses recursive cost evaluation with memoization.


## Files
Your submission should include:
- `your_source_file.cpp`
- `README.md`
- `input.txt` for testing


## Compilation
Compile the program with `g++`:

```bash
g++ your_source_file.cpp -o excursion2
