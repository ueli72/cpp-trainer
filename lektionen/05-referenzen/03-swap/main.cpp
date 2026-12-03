#include <iostream>

// Vertauscht zwei Werte - aber als KOPIEN: die Aenderung kommt
// nie beim Aufrufer an. (Absicht: Vergleich zur Referenz-Version!)
void tauschenAlsWert(int a, int b) {
    int tmp = a;
    a = b;
    b = tmp;
}

// PRE:  a und b sind Referenzen (Aliase) auf int-Variablen des Aufrufers.
// POST: Die Werte der beiden Variablen sind vertauscht.
void tauschen(int& a, int& b) {
    // TODO: Werte vertauschen (Zwischenvariable fuer den Wert nicht vergessen)
}

int main() {
    int a, b;
    std::cin >> a >> b;

    tauschenAlsWert(a, b);
    std::cout << "Als Wert: " << a << " " << b << "\n";

    tauschen(a, b);
    std::cout << "Als Referenz: " << a << " " << b << "\n";

    return 0;
}
