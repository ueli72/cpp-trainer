#include <iostream>
#include <string>

// PRE:  a und b sind ganze Zahlen.
// POST: Liefert die Summe von a und b zurueck.
int summe(int a, int b) {
    // TODO 1: das Ergebnis mit return zurueckgeben
    return 0;
}

// PRE:  a und b sind ganze Zahlen.
// POST: Liefert die Differenz a - b zurueck (in dieser Reihenfolge!).
int differenz(int a, int b) {
    // TODO 2: das Ergebnis mit return zurueckgeben
    return 0;
}

// PRE:  text ist die Beschreibung, wert der Ergebniswert.
// POST: Gibt eine Zeile "text: wert" aus. Kein Rueckgabewert!
void zeile(std::string text, int wert) {
    // TODO 3: eine Zeile "text: wert" ausgeben
}

int main() {
    int a, b;
    std::cin >> a >> b;

    zeile("Summe", summe(a, b));
    zeile("Differenz", differenz(a, b));

    return 0;
}
