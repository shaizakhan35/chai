#include <fstream>
#include <iostream>
#include <sstream>
#include "lexer.h"
using namespace std;

int main(int argc, char* argv[]) {
    // argv[1] is the file name typed after the program, e.g. ./chai examples/hello.chai
    if (argc < 2) {
        cout << "Usage: chai <file.chai>" << endl;
        return 1;
    }

    // Open the file and read all of it into one string
    ifstream file(argv[1]);
    if (!file) {
        cout << "Could not open " << argv[1] << endl;
        return 1;
    }
    stringstream buffer;
    buffer << file.rdbuf();
    string code = buffer.str();

    // Split it into tokens and print each one
    Lexer lexer(code);
    vector<Token> tokens = lexer.tokenize();
    for (Token t : tokens) {
        cout << "line " << t.line << ": '" << t.text << "' is type " << static_cast<int>(t.type) << endl;
    }
    return 0;
}