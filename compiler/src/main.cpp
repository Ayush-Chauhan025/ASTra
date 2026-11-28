#include <iostream>
#include "lexer/Token.h"
using namespace std;

int main(int argc, char* argv[]) {

    cout << "Compiler engine initialized!!!" << '\n';
    Token token{
        TokenType::INT,
        "int",
        1,
        1
    };

    std::cout << "Lexeme: " << token.lexeme << '\n';
    std::cout << "Line: " << token.line << '\n';
    std::cout << "Column: " << token.column << '\n';

    return 0;
}
