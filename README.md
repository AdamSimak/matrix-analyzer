# Matrix Analyzer (C)
A program written in C to analyze monochromatic bitmap images stored as text file.
The program finds the longest horizontal and vertical lines of black pixels (`1`s).

This project was implemented as part of university assignment to practice C programming, dynamic memory management and algorithmic problem solving.

## Features
 - Validate a bitmap file for correct format (height, width, pixel values)
 - Find the longest horizontal line of black pixels
 - Find the longest vertical line of black pixels
 - Handles dynamic memory allocation for matrices of any size
 - Command-line interface with a help/manual option

## How to Compile and Run
1. Compile the program:
   ```bash
   cc -std=c11 -Wall -Wextra -Werror matrix-analyzer.c -o matrix-analyzer
2. Run the program with a command:
   ```bash
   ./matrix-analyzer --help            # Show user manual
   ./matrix-analyzer test sample.txt   # Validate bitmap file
   ./matrix-analyzer hline sample.txt  # Find longest vertical line
   ./matrix-analyzer vline sample.txt  # Find longest vertical line

## Commands / Arguments
The program accepts the following commands:
- `--help`  
  Prints the user manual and exits.
- `test sample.txt`  
  Checks whether the given bitmap file (`sample.txt`) is valid.  
  - Prints `Valid` to stdout if the format is correct.  
  - Prints `Invalid` to stderr if the file contains illegal characters, missing values, or incorrect data.

- `hline sample.txt`  
  Finds and prints the coordinates of the first longest horizontal line of black pixels.

- `vline sample.txt`  
  Finds and prints the coordinates of the first longest vertical line of black pixels.

`sample.txt` represents the name of the file containing the bitmap matrix.

## Input File Format
The bitmap is a text file with following strcture:

1. The first line contains two integers: `height width` (number of rows and columns).
2. Following lines contain rows of pixels, where each pixelis `0` (white) or `1` (black), separated by spaces.

**Example (`sample.txt`):**

4 5

0 0 1 1 1

0 0 1 0 1

1 0 1 1 1

1 1 1 1 1

## Output Format
For `hline` and `vline` commands, the program prints the coordinates of the longest line in the following format:

`R1 C1 R2 C2`

Where:
- `R1, C1` = starting row and column
- `R2, C2` = ending row and column
  
If no black pixels (`1`) are found in the requested direction, the program prints:

`Not found`

## Example Runs
```bash
./matrix-analyzer hline sample.txt
# Output:
3 0 3 4

./matrix-analyzer vline sample.txt
# Output:
0 2 3 2
