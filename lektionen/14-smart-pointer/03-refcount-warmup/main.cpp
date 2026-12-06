#include <iostream>
#include "smart.h"
#include "tracker.h"

// ----------------------------------------------------------------------
// NOTE: Du musst den Inhalt dieser Datei höchstwahrscheinlich nicht
//       lesen und verstehen — sie zeigt dir aneinandergereiht, wie sich
//       die Besitzerzahl eines geteilten Objekts verändert.
// ----------------------------------------------------------------------

int main() {
  // Ein leeres Smart besitzt nichts — die Besitzerzahl ist 0.
  Smart a;
  std::cout << "count: " << a.get_count() << "\n";

  {
    // b erzeugt ein neues tracked-Objekt und ist sein einziger Besitzer.
    Smart b = Smart(new tracked());
    std::cout << "count: " << b.get_count() << "\n";

    {
      // c ist eine KOPIE von b — beide besitzen jetzt dasselbe Objekt.
      Smart c = b;
      std::cout << "count: " << c.get_count() << "\n";
    }
    // c wurde hier zerstört — das Objekt überlebt, weil b es noch besitzt.
    std::cout << "count: " << b.get_count() << "\n";
  }
  // Auch b wurde zerstört — als letzter Besitzer gibt es das Objekt frei.

  std::cout << "Remaining objects of class tracked: "
            << count_tracked() << "\n";
  return 0;
}
