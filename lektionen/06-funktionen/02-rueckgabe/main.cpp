#include <iostream>

// PRE:  n ist eine ganze Zahl.
// POST: Liefert true, falls n gerade ist, sonst false.
bool istGerade(int n) {
    // TODO 1: liefere das Ergebnis des Vergleichs n % 2 == 0 zurueck
    return false;
}

// PRE:  n ist eine ganze Zahl.
// POST: Liefert den Betrag von n (ohne Vorzeichen).
int betrag(int n) {
    // TODO 2: bei negativem n SOFORT -n zurueckgeben (vorzeitiges return!),
    //         sonst n selbst
    return 0;
}

// PRE:  a und b sind ganze Zahlen.
// POST: Liefert das arithmetische Mittel von a und b (als double).
double mittelwert(int a, int b) {
    // TODO 3: Mittelwert zurueckgeben (Tipp: 2.0 statt 2!)
    return 0.0;
}

int main() {
    int a, b, n;
    std::cin >> a >> b >> n;

    std::cout << "Mittelwert: " << mittelwert(a, b) << "\n";
    std::cout << "Betrag von a: " << betrag(a) << "\n";

    if (istGerade(n)) {
        std::cout << "n ist gerade\n";
    } else {
        std::cout << "n ist ungerade\n";
    }

    return 0;
}
