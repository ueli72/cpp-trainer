#include <iostream>

// ---- Vertrag (Deklarationen) - NICHT AENDERN! -----------------------
int maximum(int a, int b);
bool istSchaltjahr(int jahr);
int ziffernsumme(int n);
// ---------------------------------------------------------------------

int main() {
    int a, b, jahr, n;
    std::cin >> a >> b >> jahr >> n;

    std::cout << "Maximum: " << maximum(a, b) << "\n";
    if (istSchaltjahr(jahr)) {
        std::cout << "Schaltjahr: ja\n";
    } else {
        std::cout << "Schaltjahr: nein\n";
    }
    std::cout << "Ziffernsumme: " << ziffernsumme(n) << "\n";

    return 0;
}

// ---- Erfuellung (Definitionen) - hier unten implementieren! ----------

// PRE:  a und b sind ganze Zahlen.
// POST: Liefert den groesseren der beiden Werte.
int maximum(int a, int b) {
    // TODO 1
    return 0;
}

// PRE:  jahr ist eine Jahreszahl > 0.
// POST: Liefert true, falls jahr ein Schaltjahr ist:
//       durch 4 teilbar, ABER nicht durch 100 - ausser durch 400 teilbar.
bool istSchaltjahr(int jahr) {
    // TODO 2
    return false;
}

// PRE:  n >= 0.
// POST: Liefert die Summe der Ziffern von n.
int ziffernsumme(int n) {
    // TODO 3
    return 0;
}
