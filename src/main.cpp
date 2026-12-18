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
    Lexer lexer2("@");
    vector<Token> tokens2 = lexer2.tokenize();
    Token lastToken = tokens2.back();
    cout << "Last token text: " << lastToken.text << endl;

     // Test 3: spaces and blank lines before the x
    Lexer lexer3("   \n\n  x");
    vector<Token> tokens3 = lexer3.tokenize();
    cout << "x was found on line: " << tokens3.back().line << endl;

    // Test 4: a comment only
    Lexer lexer4("// just a note");
    vector<Token> tokens4 = lexer4.tokenize();
    cout << "Tokens found in a comment: " << tokens4.size() << endl;

    // Test 5: a keyword, a name and a number
    Lexer lexer5("let score 42");
    vector<Token> tokens5 = lexer5.tokenize();
    for (Token t : tokens5) {
        cout << "'" << t.text << "' is type " << static_cast<int>(t.type) << endl;
    }

    // Test 6: symbols, including two-character ones
    Lexer lexer6("x == 10 <= 3;");
    vector<Token> tokens6 = lexer6.tokenize();
    for (Token t : tokens6) {
        cout << "'" << t.text << "' is type " << static_cast<int>(t.type) << endl;
    }
    
    return 0;
}
