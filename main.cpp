#include<iostream>
#include"PtrSentry.hpp"
#include"Stack.hpp"
#include"myString.hpp"
#include"Queue.hpp"
#include"Token.hpp"
#define MIN_ARG 1
using namespace std;


//Operacje matematyczne
Token calculate(Token const& token,  Stack<Token>& stack) {
    Token result{"", 0};

    if (token == N) {
        Token op1 = stack.top(); stack.pop();
        result.value = -op1.value;
    } else if (token == PLUS) {
        Token op2 = stack.top(); stack.pop();
        Token op1 = stack.top(); stack.pop();
        result.value = op1.value + op2.value;
    } else if (token == MINUS) {
        Token op2 = stack.top(); stack.pop();
        Token op1 = stack.top(); stack.pop();
        result.value = op1.value - op2.value;
    } else if (token == MUL) {
        Token op2 = stack.top(); stack.pop();
        Token op1 = stack.top(); stack.pop();
        result.value = op1.value * op2.value;
    } else if (token == DIV) {
        Token op2 = stack.top(); stack.pop();
        Token op1 = stack.top(); stack.pop();
        if (op2.value == 0){
            cout << "ERROR" << endl;
            return Token{"ERROR", 0};
        } else
            result.value = op1.value / op2.value;
    } else if (token == IF) {
        Token op3 = stack.top(); stack.pop();
        Token op2 = stack.top(); stack.pop();
        Token op1 = stack.top(); stack.pop();
        result.value = (op1.value > 0) ? op2.value : op3.value;
    } else if (token == MIN) {
        Token op1 = stack.top();  stack.pop();
        result.value = op1.value;
        for (int i=1; i<token.value; ++i) {
            if (stack.top().value < result.value)
                result.value = stack.top().value;
            stack.pop();
        }
    } else if (token == MAX) {
        Token op1 = stack.top();  stack.pop();
        result.value = op1.value;
        for (int i=1; i<token.value; ++i) {
            if (stack.top().value > result.value)
                result.value = stack.top().value;
            stack.pop();
        }
    }
    return result;
}

void calculate(Queue<Token>& rpn) {
        Stack<Token> stack;
        cout << rpn << '\n';

        while (rpn) {
            if (rpn.front().isOperand()) {
                        stack.push(rpn.front());
                        rpn.popFront();
                    } else {
                        Token token = rpn.front();
                        rpn.popFront();
                        cout << token << ' ' << stack << '\n';
                        Token result = calculate(token, stack);
                        if (result.lexeme == "ERROR")
                            return;
                        stack.push(result);
                    }
                }
            cout << stack << '\n';
}

void processOperand(const myString& lexeme, Queue<Token>& rpn) {
    Token token{lexeme, 0};
    token.value = token.lexeme.toInt();
    rpn.pushBack(token);
}

void processRightParenthesis(Stack<Token>& stack, Stack<int>& commasCount, Queue<Token>& rpn) {
    Token token;
    while (stack) {
        token = stack.top();
        stack.pop();
        if (token == LPAREN)
            break;
        rpn.pushBack(token);
    }
    if (stack && (stack.top() == MIN || stack.top() == MAX))
        stack.top().value =  MIN_ARG  + commasCount.top();
    commasCount.pop();
}

void processComma(Stack<Token>& stack, Stack<int>& commasCount, Queue<Token>& rpn) {
    ++commasCount.top();
    Token token;
    while (stack) {
        token = stack.top();
        stack.pop();
        if (token == LPAREN) {
            stack.push(token);
            break;
        }
        rpn.pushBack(token);
    }
}

void processOperator(const myString& lexeme, Stack<Token>& stack, Queue<Token>& rpn) {
    Token token{lexeme, 0};
    while (stack) {
        Token top = stack.top();
        stack.pop();
        if (top == LPAREN || top.operatorPriority() < token.operatorPriority()) {
            stack.push(top);
            break;
        }
        if (token == top && top == N) {
            stack.push(top);
            break;
        }
        rpn.pushBack(top);
    }
    stack.push(token);
}

void processLexeme(const myString& lexeme, Queue<Token>& rpn, Stack<Token>& stack, Stack<int>& commasCount) {
    Token token{lexeme, 0};
    if (token.isOperand()) {
        processOperand(lexeme, rpn);
    } else if (token == LPAREN) {
        commasCount.push(0);
        stack.push(token);
    } else if (token == RPAREN) {
        processRightParenthesis(stack, commasCount, rpn);
    } else if (token == COMMA) {
        processComma(stack, commasCount, rpn);
    } else {
        processOperator(lexeme, stack, rpn);
    }
}

void clearStack(Queue<Token>& rpn, Stack<Token>& stack) {
    while (stack) {
        Token top = stack.top();
        stack.pop();
        rpn.pushBack(top);
    }
}

int main() {
    int numFormulas = 0;
    cin >> numFormulas;
    
    while (numFormulas-- > 0) {
        Queue<Token> rpn;
        Stack<Token> stack;
        Stack<int> commasCount;
        
        myString lexeme;
        while (cin >> lexeme && lexeme != DOT) {
            processLexeme(lexeme, rpn, stack, commasCount);
        }

        clearStack(rpn, stack);
        calculate(rpn);
    }

    return 0;
}
