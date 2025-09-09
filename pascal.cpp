#include <iostream>
using namespace std;

int main() {
    int rows;
    cout << "Enter number of rows for Pascal Triangle: ";
    cin >> rows;

    cout << "\nPascal Triangle Pattern\n\n";

    for (int i = 1; i <= rows; i++) {
        
        for (int j = 1; j <= rows - i; j++)
            cout << " ";

        // Print stars
        for (int j = 1; j <= 2 * i - 1; j++)
            cout << "*";

        cout << "\n";
    }

    return 0;
}
