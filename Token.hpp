#ifndef Token_hpp
#define Token_hpp

#include <stdio.h>
#include "myString.hpp"

#define PRIORITY_1 6
#define PRIORITY_2 5
#define PRIORITY_3 4
#define PRIORITY_4 3
#define PRIORITY_5 2
#define PRIORITY_6 1

myString const COMMA(","), DOT("."), PLUS("+"), MINUS("-"), MUL("*"), DIV("/"), IF("IF"), N("N"),
    MIN("MIN"), MAX("MAX"), LPAREN("("), RPAREN(")");

struct Token {
    myString lexeme;
    int value = 0;
    
    friend std::ostream& operator<<(std::ostream& os,  Token const& tok) {
        if (tok.isOperand())
            os << tok.value;
        else {
            os << tok.lexeme;
            if (0 < tok.value)
                os << tok.value;
        
        }
        
        return os;
    }
    
    friend bool operator==(Token const& left,  Token const& right) {
        return left.lexeme == right.lexeme;
    }
    
    friend bool operator==(Token const& left,  myString const& right) {
        return left.lexeme == right;
    }
    
    bool isOperand() const {
        if (lexeme==RPAREN || lexeme==LPAREN || lexeme==MAX || lexeme==MIN || lexeme==N
            || lexeme==IF || lexeme==DIV || lexeme==MUL || lexeme==MINUS || lexeme==PLUS
            || lexeme==DOT || lexeme==COMMA)
            return false;
        else
            return true;
    }
    
    int operatorPriority() const {
        if (lexeme==PLUS || lexeme==MINUS)
            return PRIORITY_6;
        else if (lexeme==MUL || lexeme==DIV)
            return PRIORITY_5;
        else if (lexeme==N)
            return PRIORITY_4;
        else if (lexeme==IF)
            return PRIORITY_3;
        else if (lexeme==MIN || lexeme==MAX)
            return PRIORITY_2;
        else if (lexeme==LPAREN || lexeme==RPAREN)
            return PRIORITY_1;
        return 0;
    }
};



#endif


