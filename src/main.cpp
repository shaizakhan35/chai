#include <cstdio>
#include <iostream>
#include "lexer.h"
using namespace std;

int main() {
    cout << "Hello from Chai" << endl;

    // Test 1: give the lexer no code at all
    Lexer lexer1("");
    vector<Token> tokens1 = lexer1.tokenize();
    cout << "Tokens found in empty code: " << tokens1.size() << endl;

    // Test 2: give the lexer the code "x"
    Lexer lexer2("x");
    vector<Token> tokens2 = lexer2.tokenize();
    Token lastToken = tokens2.back();
    cout << "Last token text: " << lastToken.text << endl;
    return 0;
}