#include <iostream>

// PRE:  res ist eine Referenz auf eine int-Variable des Aufrufers;
//       a und b sind const-Referenzen und werden nur gelesen.
// POST: res enthaelt die Summe der Werte von a und b.
void add(int& res, const int& a, const int& b) {
    // TODO: Summe von a und b in res schreiben.
    // (a und b sind const - nur LESEN. Schreiben darfst du nur in res.)
}

int main() {
    int a, b;
    int summe = 0;
    std::cin >> a >> b;

    add(summe, a, b);
    std::cout << "Summe: " << summe << "\n";

    return 0;
}
