#pragma once
#include <cstddef>
#include "lexer/Token.h"
#include <string>
#include <vector>

class Lexer {
    public:
        // no implicit conversion allowed
        explicit Lexer(const std::string& code): source(code){}
        const std::vector<Token>& scanTokens();
        struct LexerError {
            std::string message;
            int line;
            int column;
        };
        const std::vector<LexerError>& getErrors() const {
            return errors;
        }
    private:
        std::string source;
        std::vector<Token> tokens;
        std::size_t start = 0;
        std::size_t current = 0;
        int line = 1;
        int column = 1;
        int startLine = 1;
        int startColumn = 1;
        std::vector<LexerError> errors;
        bool isAtEnd() const;
        char advance();
        char peek() const;
        char peekNext() const;
        bool match(char toMatch);
        void skipWhitespaceAndComments();
        void scanToken();
        void addToken(TokenType type);
        bool isAlpha(char c) const;
        bool isDigit(char c) const;
        void scanIdentifier();
        void scanNumber();
        void reportError(const std::string& message);
};