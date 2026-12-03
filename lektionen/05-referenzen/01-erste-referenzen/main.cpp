#include <iostream>

// PRE:  r ist eine Referenz (Alias) auf eine int-Variable des Aufrufers.
// POST: Die Variable hinter dem Alias hat den Wert wert.
void setze(int& r, int wert) {
    // TODO 1: weise dem Alias r den Wert wert zu.
    // (Kein * noetig - r IST die Variable, nur unter zweitem Namen.)
}

// PRE:  n ist eine Referenz (Alias) auf eine int-Variable des Aufrufers.
// POST: Die Variable hinter dem Alias ist um 1 groesser.
void hochzaehlen(int& n) {
    // TODO 2: erhoehe n um 1
}

int main() {
    int x;
    int wert;
    std::cin >> x >> wert;

    // Alias im eigenen Block: alias und x sind DASSELBE Kaestchen.
    int& alias = x;
    alias = 99;                     // schreibt 99 in x!
    std::cout << "Nach Alias: " << x << "\n";

    setze(x, wert);
    std::cout << "Nach setze: " << x << "\n";

    hochzaehlen(x);
    std::cout << "Nach hochzaehlen: " << x << "\n";

    return 0;
}
