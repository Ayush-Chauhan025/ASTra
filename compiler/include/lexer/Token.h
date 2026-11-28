#pragma once
#include <string>

enum class TokenType{
    INT, BOOL, TRUE, FALSE, IF, ELSE, WHILE, PRINT,
    IDENTIFIER,
    INTEGER_LITERAL,
    PLUS, MINUS, STAR, SLASH, PERCENT,
    LESS, GREATER, LESS_EQUAL, GREATER_EQUAL,
    EQUAL_EQUAL, BANG_EQUAL,
    AND_AND, OR_OR, BANG,
    ASSIGN,
    LEFT_PAREN, RIGHT_PAREN, LEFT_BRACE, RIGHT_BRACE, SEMICOLON,
    EOF_TOKEN
};

struct Token{
    TokenType type;
    std::string lexeme;
    int line;
    int column;
};