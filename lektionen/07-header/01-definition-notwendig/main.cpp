#include <iostream>

// PRE:  n >= 0 ist eine ganze Zahl.
// POST: Liefert true, falls n gerade ist.
bool istGerade(int n) {
    if (n == 0) {
        return true;
    }
    return istUngerade(n - 1);   // ruft die Schwesterfunktion auf
}

// PRE:  n >= 0 ist eine ganze Zahl.
// POST: Liefert true, falls n ungerade ist.
bool istUngerade(int n) {
    if (n == 0) {
        return false;
    }
    return istGerade(n - 1);     // ... und zurueck
}

// PRE:  n ist eine ganze Zahl.
// POST: Liefert den Nachfolger von n.
int nachfolger(int n) {
    return n + 1;
}

int main() {
    int n;
    std::cin >> n;

    if (istGerade(n)) {
        std::cout << "n ist gerade\n";
    } else {
        std::cout << "n ist ungerade\n";
    }
    std::cout << "Nachfolger: " << nachfolger(n) << "\n";

    return 0;
}
