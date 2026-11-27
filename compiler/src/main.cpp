#include <iostream>
using namespace std;

int main(int argc, char* argv[]) {

    cout << "Compiler engine initialized!!!" << '\n';

    if (argc > 1) {
        cout << "Arguments received:\n";

        for (int i = 1; i < argc; i++) {
            cout << argv[i] << '\n';
        }
    }

    return 0;
}
