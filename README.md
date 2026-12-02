# Scientific Calculator (C)

A menu-driven scientific calculator developed using the C programming language. The application supports basic arithmetic, advanced mathematical operations, trigonometric functions, logarithms, factorial calculations, and persistent calculation history.

## Features

### Basic Arithmetic
- Addition
- Subtraction
- Multiplication
- Division

### Advanced Mathematics
- Power calculations
- Square root
- Modulus (remainder)
- Factorial (0–20)

### Scientific Functions
- Sine (sin)
- Cosine (cos)
- Tangent (tan)
- Common logarithm (log10)
- Natural logarithm (ln)

### Additional Features
- Continuous menu-driven interface
- Persistent calculation history
- View previous calculations
- Clear calculation history
- Input validation and error handling
- Protection against division by zero
- Mathematical domain validation

## Technologies Used

- C programming language
- GCC compiler
- Standard C libraries
- Math library (`libm`)
- Git and GitHub
- Visual Studio Code

## Requirements

- Windows, Linux, or another GCC-supported operating system
- GCC compiler
- Visual Studio Code (recommended)

## Installation and Setup

1. Clone the repository:

   ```bash
   git clone YOUR_GITHUB_REPOSITORY_URL
   ```

2. Navigate into the project directory:

   ```bash
   cd ScientificCalculator
   ```

3. Compile the program:

   ```bash
   gcc main.c -o calculator.exe -lm
   ```

4. Run the calculator on Windows:

   ```powershell
   .\calculator.exe
   ```

   On Linux:

   ```bash
   gcc main.c -o calculator -lm
   ./calculator
   ```

## How to Use

1. Launch the calculator.
2. Select an operation from the displayed menu.
3. Enter the required number or numbers.
4. View the calculation result.
5. Continue performing calculations without restarting the program.
6. Select option 14 to view calculation history.
7. Select option 15 to clear calculation history.
8. Select option 0 to exit.

**Note:** Trigonometric functions accept angles in degrees.

## Project Structure

```text
ScientificCalculator/
│
├── main.c          # Main calculator source code
├── README.md       # Project documentation
├── .gitignore      # Git ignore configuration
└── history.txt     # Generated calculation history
```

The executable is generated during compilation and is not stored in the repository.

## Error Handling

The application validates user input and handles common mathematical errors, including:

- Division by zero
- Modulus by zero
- Square root of negative numbers
- Logarithms of non-positive numbers
- Undefined tangent values
- Invalid factorial inputs
- Invalid numerical input

## Future Improvements

- Graphical user interface (GUI)
- Scientific notation
- More advanced mathematical functions
- Export calculation history
- Unit conversion functionality

## Author
mohamed idris

idrismohammed516@gmail.com

Developed as a C programming and software development project.

## License

This project is open source and available for educational and learning purposes.
