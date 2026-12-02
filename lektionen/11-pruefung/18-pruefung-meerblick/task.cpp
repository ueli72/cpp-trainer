#include <vector>
#include "task.h"

// PRE:  heights enthält die Gebäudehöhen von links nach rechts (Werte < 0
//       wurden vom Harness bereits zu 0 gemacht); das Meer liegt RECHTS.
// POST: liefert die Indizes aller Gebäude mit Meerblick (aufsteigend).
//
// Regel (aus der Abbildung zur Aufgabe): Ein Gebäude i sieht das Meer,
// wenn kein Gebäude weiter rechts mit seiner 45°-Schattengrenze strictly
// darüber hängt, d.h. wenn für alle j > i gilt:
//       heights[i] >= heights[j] - (j - i)
// (genau auf der Schattengrenze zählt noch als "sieht das Meer")
std::vector<int> buildings_sea_view(const std::vector<int>& heights) {
  std::vector<int> result;

  // TODO

  return result;
}

// PRE:  heights enthält die Gebäudehöhen von links nach rechts; der
//       Strand liegt UNTEN RECHTS (Blick von der Spitze 45° nach
//       rechts unten).
// POST: liefert die Indizes aller Gebäude mit Strandblick (aufsteigend).
//
// Regel (Spiegelbild zum Meerblick): Gebäude i sieht den Strand, wenn
// für alle j < i gilt:
//       heights[i] >= heights[j] - (i - j)
std::vector<int> buildings_beach_view(const std::vector<int>& heights) {
  std::vector<int> result;

  // TODO

  return result;
}
