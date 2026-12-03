#include <iostream>

// Referenz muss sofort initialisiert werden - hier fehlt das:
int& alias_kaputt;

// POST: res enthaelt die Summe von a und b.
void add(int res, const int& a, const int& b) {
    res = a + b;
}

// POST: Die Werte von a und b sind vertauscht.
void tauschen(int& a, int& b) {
    int tmp = a;
    a = b;
}

// POST: n ist verdoppelt.
void verdoppeln(const int& n) {
    n = n * 2;
}

// POST: Liefert den Nachfolger von n.
int& naechste(int n) {
    n = n + 1;
    return n;
}

int main() {
    int a, b;
    std::cin >> a >> b;

    int summe = 0;
    add(summe, a, b);
    std::cout << "Summe: " << summe << "\n";

    tauschen(a, b);
    std::cout << "Getauscht: " << a << " " << b << "\n";

    verdoppeln(a);
    std::cout << "Verdoppelt: " << a << "\n";

    std::cout << "Naechste: " << naechste(b) << "\n";

    return 0;
}
