#include <iostream>

// Teil A - ein Ergebnis: das geht ganz ohne Referenzen.
// PRE:  n eine ganze Zahl, faktor >= 0.
// POST: Liefert n * faktor zurueck.
int vervielfaeltigen(int n, int faktor) {
    // TODO A: Ergebnis mit return liefern
    return 0;
}

// Teil B - ZWEI Ergebnisse auf einmal:
// return kann nur einen Wert liefern, Kopien kommen nicht beim
// Aufrufer an. NUR mit Referenzen loesbar!
// PRE:  quadrat und kubik sind Referenzen (Aliase) auf Variablen des Aufrufers.
// POST: quadrat enthaelt n*n, kubik enthaelt n*n*n.
void quadraKubik(int n, int& quadrat, int& kubik) {
    // TODO B: quadrat und kubik fuellen
}

int main() {
    int n;
    std::cin >> n;

    std::cout << "Fuenffach: " << vervielfaeltigen(n, 5) << "\n";

    int quadrat = 0;
    int kubik = 0;
    quadraKubik(n, quadrat, kubik);
    std::cout << "Quadrat: " << quadrat << "\n";
    std::cout << "Kubik: " << kubik << "\n";

    return 0;
}
