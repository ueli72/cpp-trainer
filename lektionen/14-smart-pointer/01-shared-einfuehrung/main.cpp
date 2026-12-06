#include <iostream>
#include <memory>

// std::shared_ptr besitzt ein Objekt GEMEINSAM mit allen seinen Kopien.
// Ein Zähler (use_count) zählt, wie viele shared_ptr dasselbe Objekt
// besitzen. Sinkt er auf 0, räumt der letzte Besitzer automatisch auf.

int main() {
    int wert;
    std::cin >> wert;

    // TODO 1: Erzeuge einen std::shared_ptr<int> namens `a`, der auf eine
    //   neue int mit dem eingelesenen Wert zeigt. Am einfachsten mit
    //   std::make_shared<int>(wert).

    // TODO 2: Kopiere `a` in einen zweiten shared_ptr `b`.
    //   Gib dann aus, wie viele Besitzer das Objekt jetzt hat:
    //   "count: " << a.use_count()   →  count: 2

    {
        // TODO 3: Kopiere `a` in diesem inneren Block noch einmal (Variable `c`)
        //   und gib die Besitzerzahl aus  →  count: 3

        // (der Block endet hier: `c` wird zerstört — das Objekt überlebt,
        //  weil `a` und `b` es noch besitzen)
    }

    // TODO 4: Gib nach dem Block die Besitzerzahl aus  →  count: 2

    // TODO 5: Gib `b` mit b.reset() frei und gib erneut aus  →  count: 1

    // TODO 6: Gib den Wert des Objekts über `a` aus:
    //   "Wert: " << *a          (mit * dereferenzierst du den shared_ptr)

    return 0;
}
