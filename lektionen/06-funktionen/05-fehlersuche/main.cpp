#include <iostream>

// POST: Liefert das Produkt von a und b.
int produkt(int a, int b) {
    int p = a * b
    return p;
}

// POST: Liefert die Differenz a - b.
int differenz(int a, int b) {
    int d = a - b;
}

// POST: Liefert das Mittel von a und b (als double).
double mittel(int a, int b) {
    return (a + b) / 2;
}

// POST: n ist halbiert (ganzzahlig).
void halbiere(int& n) {
    return n / 2;
}

// POST: Die Werte von a und b sind vertauscht.
void tauschen(int a, int b) {
    int tmp = a;
    a = b;
    b = tmp;
}

int main() {
    int a, b;
    std::cin >> a >> b;

    std::cout << "Produkt: " << produkt(a, b) << "\n";
    std::cout << "Differenz: " << differenz(a, b) << "\n";
    std::cout << "Mittel: " << mittel(a, b) << "\n";

    halbiere(b);
    std::cout << "Halbiert: " << b << "\n";

    tauschen(a, b);
    std::cout << "Getauscht: " << a << " " << b << "\n";

    return 0;
}
