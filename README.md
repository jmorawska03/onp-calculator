# Reverse Polish Notation Calculator
An integer expression evaluator that transforms infix expressions into Reverse Polish Notation and computes their results. The project was developed for an **Algorithms and Data Structures** course, focusing on stack-based processing, expression conversion, operator precedence and manual memory management. The calculator supports arithmetic operations, unary negation, parentheses, and functions with a variable number of arguments.

## Technologies
* **Language**: C++
* **Data Structure**s: Custom, dynamically allocated linked-list-based stack and queue.
* **Architecture constraints**: The project strictly avoids the C++ Standard Template Library (STL), including <string>, <stack> and  <queue> relying solely on custom implementations.

## Key Features
* **Infix to Postfix Conversion:** Converts expressions to Reverse Polish Notation on the fly, without storing the complete input formula in memory.
* **Custom Stack and Queue Implementation:** Uses a pointer-based linked list to dynamically implement `push`and `pop` operations.
* **Operator Precedence:** Handles arithmetic operators (`+`, `-`, `*`, `/`) according to their precedence rules.
* **Function Support:** Implements unary negation with `N`, conditional evaluation with `IF(a, b, c)`, and variadic `MIN` and `MAX` functions.
* **Argument Tracking:** Dynamically determines the number of arguments passed to `MIN` and `MAX` during expression processing.
* **Execution Trace:** Displays the resulting postfix notation and the stack contents before each calculation step.
* **Error Handling:** Detects division by zero, outputs `ERROR`, and continues processing the remaining expressions.


## Input
The program reads:
* `n` — the number of expressions;
* `n` valid expressions written in infix notation.
Each expression ends with a dot (`.`), and every token is separated by whitespace.

Operands are positive integers, while operators and functions are represented by their specified characters or names.
### Supported Operations

| Operation          | Description                                   |
| ------------------ | --------------------------------------------- |
| `a + b`            | Addition                                      |
| `a - b`            | Subtraction                                   |
| `a * b`            | Multiplication                                |
| `a / b`            | Integer division                              |
| `N a`              | Unary negation                                |
| `IF(a,b,c)`        | Returns `b` if `a > 0`, otherwise returns `c` |
| `MIN(a1, a2, ...)` | Returns the smallest argument                 |
| `MAX(a1, a2, ...)` | Returns the largest argument                  |

### Example Input

```text
4
MIN ( 100 , MAX ( 1 , 34 , 2 ) , 80 , MIN ( 66 , 36 , 35 , 77 ) , 50 , 60 ) .
2 + MIN ( 100 , MAX ( 1 , 6 * 5 + 2 , 2 ) , 80 , MIN ( 66 , 36 , 35 , 77 ) , 50 , 60 ) * 3 .
N 400 + ( 11 - ( 3 * 2 ) ) / 2 + N N 200 .
IF ( ( 6 + 8 ) , ( 4 / 2 ) , MIN ( 8 , 2 , 1 , 0 , 3 ) ) * 2 * 6 / N ( 3 ) .
```

## Setup and Execution

1. Clone the repository to your local machine.
2. Navigate to the project directory in your terminal.
3. Compile the source code using the command: g++ main.cpp -o calculator -Wall -Wextra
4. Run the application and provide the input via standard input: ./calculator < input.txt


