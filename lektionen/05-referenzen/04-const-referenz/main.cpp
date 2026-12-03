#include <iostream>

// PRE:  a und b sind const-Referenzen (nur lesen);
//       klein und gross sind Referenzen auf int-Variablen des Aufrufers.
// POST: klein enthaelt den kleineren, gross den groesseren der beiden Werte.
void minmax(const int& a, const int& b, int& klein, int& gross) {
    // TODO: klein und gross fuellen.
    // (a und b nur LESEN - schreiben darfst du nur in klein und gross.)
}

int main() {
    int a, b;
    int klein = 0;
    int gross = 0;
    std::cin >> a >> b;

    minmax(a, b, klein, gross);
    std::cout << "Klein: " << klein << "\n";
    std::cout << "Gross: " << gross << "\n";

    return 0;
}
