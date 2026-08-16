# 🧮 Command-Line Calculator (C++)

A simple **Command-Line Calculator** built in **C++** that performs basic arithmetic operations, power, square root, and includes **memory functions** similar to a physical calculator.

## 🚀 Features

- ➕ Addition
- ➖ Subtraction
- ✖️ Multiplication
- ➗ Division
- 📌 Modulo
- 🔢 Power
- √ Square Root
- 💾 Memory Functions
  - M+ (Add result to memory)
  - M- (Subtract result from memory)
  - MR (Recall memory)
  - MC (Clear memory)
- 📖 Help Command
- ❌ Exit Command
- Input Validation
- Division by Zero Handling
- Square Root Validation
- Supports Decimal Numbers

---

## 🛠️ Tech Stack

- **Language:** C++
- **Compiler:** g++
- **Libraries Used**
  - iostream
  - cmath
  - string
  - sstream
  - iomanip
  - cctype

---

## 📂 Project Structure

```
calculator.cpp
README.md
```

---

## ⚙️ Compilation

Using g++:

```bash
g++ calculator.cpp -o calculator
```

or

```bash
g++ -o calculator calculator.cpp -lm
```

---

## ▶️ Run

Windows

```bash
calculator.exe
```

Linux / Mac

```bash
./calculator
```

---

## 📌 Supported Commands

### Arithmetic Operations

```
10 + 20
50 - 12
5 * 8
100 / 4
20 % 3
2 ^ 5
```

### Square Root

```
sqrt 25
```

---

## 💾 Memory Commands

| Command | Description |
|----------|-------------|
| M+ | Add last result to memory |
| M- | Subtract last result from memory |
| MR | Recall memory value |
| MC | Clear memory |

Example

```
calc> 10 + 20
30

calc> M+

calc> MR
30

calc> 5 + 5
10

calc> M+

calc> MR
40
```

---

## 📖 Help

```
help
```

Displays all available commands.

---

## ❌ Exit

```
exit
```

or

```
quit
```

---

## 🛡 Error Handling

The calculator handles various invalid inputs gracefully.

- Division by Zero
- Modulo by Zero
- Invalid Commands
- Invalid Numbers
- Negative Square Root
- Missing Operands

---

## 🧠 Working Flow

```
User Input
      │
      ▼
Command Parser
      │
      ▼
Operation Detection
      │
      ▼
Arithmetic / Memory Function
      │
      ▼
Result
      │
      ▼
Display Output
```

---

## 📷 Sample Output

```
================================
  WELCOME TO CALCULATOR
  Type 'help' for commands
  Type 'exit' to quit
================================

calc> 10 + 20
30.0000

calc> M+
Memory updated to: 30.0000

calc> MR
Memory value: 30.0000

calc> sqrt 81
9.0000

calc> exit
Thank you for using Calculator. Goodbye!
```

---

## 📚 Concepts Used

- Functions
- Loops
- Conditional Statements
- Exception Handling
- String Parsing
- Global Variables
- Mathematical Functions
- Input Validation
- Memory Management
- Command Line Interface (CLI)

---

## 🔮 Future Improvements

- Scientific Calculator Functions
- Trigonometric Operations
- Logarithmic Functions
- Expression Evaluation (e.g. `2+3*4`)
- Calculation History
- Save History to File
- Dark/Light Console Theme
- GUI Version

---

## 👨‍💻 Author

**Rohit Brithwal**
