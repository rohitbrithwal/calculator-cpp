/*
 * ============================================================
 *   COMMAND-LINE CALCULATOR
 *   A simple calculator with memory functions
 *   Compile: g++ -o calculator calculator.cpp -lm
 *   Run    : ./calculator
 * ============================================================
 */

#include <iostream>
#include <cmath>
#include <string>
#include <sstream>
#include <iomanip>
#include <cctype>

using namespace std;

// Global memory register
double memory = 0.0;
double lastResult = 0.0;
bool hasResult = false;

// ============================================================
//  OPERATION FUNCTIONS
// ============================================================

double add(double a, double b) {
    return a + b;
}

double subtract(double a, double b) {
    return a - b;
}

double multiply(double a, double b) {
    return a * b;
}

bool divide(double a, double b, double& result) {
    if (b == 0.0) {
        cout << "Error: Division by zero!\n";
        return false;
    }
    result = a / b;
    return true;
}

bool modulo(double a, double b, double& result) {
    if (b == 0.0) {
        cout << "Error: Modulo by zero!\n";
        return false;
    }
    result = fmod(a, b);
    return true;
}

double power(double base, double exponent) {
    return pow(base, exponent);
}

bool squareRoot(double a, double& result) {
    if (a < 0.0) {
        cout << "Error: Cannot take square root of negative number!\n";
        return false;
    }
    result = sqrt(a);
    return true;
}

// ============================================================
//  MEMORY FUNCTIONS
// ============================================================

void memoryAdd() {
    if (!hasResult) {
        cout << "Error: No previous result to add to memory!\n";
        return;
    }
    memory += lastResult;
    cout << "M+ -> Memory updated to: " << fixed << setprecision(4) << memory << "\n";
}

void memorySubtract() {
    if (!hasResult) {
        cout << "Error: No previous result to subtract from memory!\n";
        return;
    }
    memory -= lastResult;
    cout << "M- -> Memory updated to: " << fixed << setprecision(4) << memory << "\n";
}

void memoryRecall() {
    cout << "Memory value: " << fixed << setprecision(4) << memory << "\n";
    lastResult = memory;
    hasResult = true;
}

void memoryClear() {
    memory = 0.0;
    cout << "Memory cleared!\n";
}

// ============================================================
//  UTILITY FUNCTIONS
// ============================================================

void showHelp() {
    cout << "\n";
    cout << "====== CALCULATOR HELP ======\n";
    cout << "Operations:\n";
    cout << "  <a> + <b>    Addition\n";
    cout << "  <a> - <b>    Subtraction\n";
    cout << "  <a> * <b>    Multiplication\n";
    cout << "  <a> / <b>    Division\n";
    cout << "  <a> % <b>    Modulo\n";
    cout << "  <a> ^ <b>    Power\n";
    cout << "  sqrt <a>     Square root\n";
    cout << "\nMemory Commands:\n";
    cout << "  M+           Add result to memory\n";
    cout << "  M-           Subtract result from memory\n";
    cout << "  MR           Recall memory\n";
    cout << "  MC           Clear memory\n";
    cout << "\nOther:\n";
    cout << "  help         Show this help\n";
    cout << "  exit         Quit calculator\n";
    cout << "=============================\n\n";
}

string toUpperCase(string str) {
    for (char& c : str) {
        c = toupper(c);
    }
    return str;
}

// ============================================================
//  MAIN CALCULATOR LOGIC
// ============================================================

int main() {
    cout << "\n================================\n";
    cout << "  WELCOME TO CALCULATOR\n";
    cout << "  Type 'help' for commands\n";
    cout << "  Type 'exit' to quit\n";
    cout << "================================\n\n";

    string input;

    while (true) {
        cout << "calc> ";
        getline(cin, input);

        // Remove whitespace
        if (input.empty()) continue;

        // Convert to uppercase for command checking
        string upperInput = toUpperCase(input);

        // ---- EXIT COMMAND ----
        if (upperInput == "EXIT" || upperInput == "QUIT") {
            cout << "Thank you for using Calculator. Goodbye!\n\n";
            break;
        }

        // ---- HELP COMMAND ----
        if (upperInput == "HELP") {
            showHelp();
            continue;
        }

        // ---- MEMORY COMMANDS ----
        if (upperInput == "M+") {
            memoryAdd();
            continue;
        }
        if (upperInput == "M-") {
            memorySubtract();
            continue;
        }
        if (upperInput == "MR") {
            memoryRecall();
            continue;
        }
        if (upperInput == "MC") {
            memoryClear();
            continue;
        }

        // ---- SQRT COMMAND ----
        if (upperInput.substr(0, 4) == "SQRT") {
            string numStr = input.substr(4);
            // Remove leading whitespace
            numStr.erase(0, numStr.find_first_not_of(" \t"));
            
            if (numStr.empty()) {
                cout << "Error: Usage is 'sqrt <number>'\n";
                continue;
            }

            try {
                double num = stod(numStr);
                double result = 0.0;
                if (squareRoot(num, result)) {
                    cout << "sqrt(" << fixed << setprecision(4) << num << ") = " 
                         << fixed << setprecision(4) << result << "\n";
                    lastResult = result;
                    hasResult = true;
                }
            } catch (...) {
                cout << "Error: Invalid number!\n";
            }
            continue;
        }

        // ---- BINARY OPERATIONS: a op b ----
        double a, b, result;
        char op = '\0';
        bool validOperation = false;

        // Find the operator (skip first character to allow negative numbers)
        size_t opPos = string::npos;
        for (size_t i = 1; i < input.length(); i++) {
            if (input[i] == '+' || input[i] == '-' || input[i] == '*' || 
                input[i] == '/' || input[i] == '%' || input[i] == '^') {
                // Check if it's part of scientific notation (e.g., 1e-5)
                if ((input[i] == '+' || input[i] == '-') && i > 0 && 
                    (input[i-1] == 'e' || input[i-1] == 'E')) {
                    continue;
                }
                opPos = i;
                op = input[i];
                break;
            }
        }

        if (opPos == string::npos) {
            // Maybe it's just a number
            try {
                double num = stod(input);
                cout << "= " << fixed << setprecision(4) << num << "\n";
                lastResult = num;
                hasResult = true;
                continue;
            } catch (...) {
                cout << "Error: Unknown command or invalid format!\n";
                continue;
            }
        }

        // Extract operands
        string leftStr = input.substr(0, opPos);
        string rightStr = input.substr(opPos + 1);

        // Remove whitespace
        leftStr.erase(0, leftStr.find_first_not_of(" \t"));
        leftStr.erase(leftStr.find_last_not_of(" \t") + 1);
        rightStr.erase(0, rightStr.find_first_not_of(" \t"));
        rightStr.erase(rightStr.find_last_not_of(" \t") + 1);

        if (leftStr.empty() || rightStr.empty()) {
            cout << "Error: Missing operand!\n";
            continue;
        }

        // Parse operands
        try {
            a = stod(leftStr);
            b = stod(rightStr);
        } catch (...) {
            cout << "Error: Invalid number!\n";
            continue;
        }

        // Perform operation
        switch (op) {
            case '+':
                result = add(a, b);
                validOperation = true;
                break;
            case '-':
                result = subtract(a, b);
                validOperation = true;
                break;
            case '*':
                result = multiply(a, b);
                validOperation = true;
                break;
            case '/':
                validOperation = divide(a, b, result);
                break;
            case '%':
                validOperation = modulo(a, b, result);
                break;
            case '^':
                result = power(a, b);
                validOperation = true;
                break;
            default:
                cout << "Error: Unknown operator!\n";
                continue;
        }

        if (validOperation) {
            cout << fixed << setprecision(4) << a << " " << op << " " 
                 << b << " = " << result << "\n";
            lastResult = result;
            hasResult = true;
        }
    }

    return 0;
}
