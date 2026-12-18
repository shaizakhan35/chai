#include <iostream>
#include "../src/ast.h"   // ../ = up one folder, since this file is in tests/
using namespace std;

int main() {
    // Building 2 + 3 * 4 by hand to see what the tree should look like.
    // * has to happen first, so it goes lower down, under the +.
    auto multiply = makeBinary("*", makeNumber(3), makeNumber(4));
    auto tree = makeBinary("+", makeNumber(2), std::move(multiply));

    // Should print (2 + (3 * 4))
    cout << "Tree for 2 + 3 * 4: " << toString(*tree) << endl;
    return 0;
}