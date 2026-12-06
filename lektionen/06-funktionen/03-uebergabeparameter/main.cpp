#include <iostream>

// Demo (fertig): x ist eine KOPIE - der Aufrufer sieht nichts davon.
void verhunsten(int x) {
    x = 0;
}

// PRE:  exponent >= 0.
// POST: Liefert basis hoch exponent.
int potenz(int basis, int exponent) {
    // TODO: in einer Schleife multiplizieren (Startwert 1!)
    //       Reihenfolge der Parameter beachten: potenz(2, 3) = 2*2*2 = 8
    return 0;
}

int main() {
    int basis, exponent;
    std::cin >> basis >> exponent;

    verhunsten(basis);
    std::cout << "Basis nach verhunsten: " << basis << "\n";

    std::cout << "Potenz: " << potenz(basis, exponent) << "\n";

    return 0;
}
