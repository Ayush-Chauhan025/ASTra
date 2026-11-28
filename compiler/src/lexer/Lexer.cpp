#include "lexer/Lexer.h"
#include <string>
#include <unordered_map>

bool Lexer::isAtEnd() const {
    return current >= source.length();
}

char Lexer::peek() const {
    if(isAtEnd()) return '\0';
    return source[current];
}

char Lexer::advance() {
    if (isAtEnd()) return '\0';
    char to_consume = source[current++];
    if (to_consume == '\r') {
        if (peek() != '\n') {
            line++;
            column = 1;
        } else {
            column++;
        }
    } else if(to_consume == '\n'){
        line++;
        column = 1;
    } else {
        column++;
    }
    return to_consume;
}

char Lexer::peekNext() const { 
    if(isAtEnd() || current + 1 >= source.length()) return '\0';
    return source[current + 1];
}

bool Lexer::match(char toMatch) {
    if(isAtEnd()) return false;
    if(peek() == toMatch) {
        advance();
        return true;
    }
    return false;
}

void Lexer::addToken(TokenType type){
    std::string lexeme = source.substr(start, current - start);
    Token token;
    token.type = type;
    token.lexeme = lexeme;
    token.line = startLine;
    token.column = startColumn;
    tokens.push_back(token);
}

void Lexer::skipWhitespaceAndComments() {
    while(!isAtEnd()){
        if(peek() == '/' and peekNext() == '/') {
            advance();
            advance();
            while (!isAtEnd() && peek() != '\n' && peek() != '\r'){
                advance();
            }
            continue;
        }
        char cur = peek();
        if(cur == ' ' || cur == '\r' || cur == '\t'){
            advance();
            continue;
        }
        if(cur == '\n'){
            advance();
            continue;
        }
        break;
    }
}

bool Lexer::isAlpha(char c) const {
    return ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c == '_'));
}
bool Lexer::isDigit(char c) const{
    return c >= '0' && c <= '9';
}

void Lexer::reportError(const std::string& message) {
    LexerError error;
    error.message = message;
    error.line = startLine;
    error.column = startColumn;

    errors.push_back(error);
}

void Lexer::scanIdentifier(){
    static const std::unordered_map<std::string, TokenType> keywords = {
        {"int", TokenType::INT},
        {"bool", TokenType::BOOL},
        {"true", TokenType::TRUE},
        {"false", TokenType::FALSE},
        {"if", TokenType::IF},
        {"else", TokenType::ELSE},
        {"while", TokenType::WHILE},
        {"print", TokenType::PRINT}
    };
    while(isAlpha(peek()) || isDigit(peek())){
        advance();
    }

    std::string lexeme = source.substr(start, current - start);
    auto it = keywords.find(lexeme);
    if (it != keywords.end()) {
        addToken(it->second);
    } else {
        addToken(TokenType::IDENTIFIER);
    }
}

void Lexer::scanNumber() {
    while(isDigit(peek())){
        advance();
    }
    if (isAlpha(peek())) {
        while (isAlpha(peek()) || isDigit(peek())) {
            advance();
        }
        std::string lexeme = source.substr(start, current - start);
        reportError("Invalid number literal: " + lexeme);
        return;
    }
    addToken(TokenType::INTEGER_LITERAL);
}

void Lexer::scanToken(){
    char cur = advance();
    if(isAlpha(cur)){
        // identifier or keyword
        scanIdentifier();
        return;
    } else if(isDigit(cur)){
        // integer literal
        scanNumber();
        return;
    } else {
        // operators and delimiters
        switch (cur) {
            // Arithmetic operators
            case '+':
                addToken(TokenType::PLUS);
                break;

            case '-':
                addToken(TokenType::MINUS);
                break;

            case '*':
                addToken(TokenType::STAR);
                break;

            case '/':
                addToken(TokenType::SLASH);
                break;

            case '%':
                addToken(TokenType::PERCENT);
                break;

            // Assignment and equality
            case '=':
                addToken(match('=') ? TokenType::EQUAL_EQUAL : TokenType::ASSIGN);
                break;

            // Logical NOT and inequality
            case '!':
                addToken(match('=') ? TokenType::BANG_EQUAL : TokenType::BANG);
                break;

            // Relational operators
            case '<':
                addToken(match('=') ? TokenType::LESS_EQUAL : TokenType::LESS);
                break;

            case '>':
                addToken(match('=') ? TokenType::GREATER_EQUAL : TokenType::GREATER);
                break;

            // Logical AND
            case '&':
                if (match('&')) {
                    addToken(TokenType::AND_AND);
                } else {
                    reportError("Unexpected '&'. Expected '&&'.");
                }
                break;

            // Logical OR
            case '|':
                if (match('|')) {
                    addToken(TokenType::OR_OR);
                } else {
                    reportError("Unexpected '|'. Expected '||'.");
                }
                break;

            // Parentheses
            case '(':
                addToken(TokenType::LEFT_PAREN);
                break;

            case ')':
                addToken(TokenType::RIGHT_PAREN);
                break;

            // Braces
            case '{':
                addToken(TokenType::LEFT_BRACE);
                break;

            case '}':
                addToken(TokenType::RIGHT_BRACE);
                break;

            // Statement terminator
            case ';':
                addToken(TokenType::SEMICOLON);
                break;

            // Unknown character
            default:
                reportError( "Unexpected character: " + std::string(1, cur));
                break;
        }
    }
}

const std::vector<Token>& Lexer::scanTokens() {
    tokens.clear();
    errors.clear();

    start = 0;
    current = 0;

    line = 1;
    column = 1;

    startLine = 1;
    startColumn = 1;
    while(!isAtEnd()){
        skipWhitespaceAndComments();
        if(isAtEnd()) break;
        start = current;
        startLine = line;
        startColumn = column;
        scanToken();
    }
    Token eofToken{
        TokenType::EOF_TOKEN,
        "",
        line,
        column
    };

    tokens.push_back(eofToken);
    return tokens;
}