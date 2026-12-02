# Prüfungsfragen 18 — Sea or Beach View

## Ziel

Zwei spiegelbildliche Sichtaufgaben: Welche Gebäude sehen das
**Meer** (rechts), welche den **Strand** (unten rechts)? Eine der
schöneren Aufgaben der neuen Serie — mit Bildern zur Aufgabe
(`images/` in den Original-Exporten).

## Aufgabe

In `task.cpp` sind zwei Funktionen vorgegeben (Deklarationen in
`task.h`):

- `buildings_sea_view(heights)` — das Meer liegt **rechts**. Gebäude
  `i` sieht das Meer, wenn kein Gebäude weiter rechts mit seiner
  45°-Schattengrenze strictly darüber ragt:
  für alle `j > i` gilt `heights[i] >= heights[j] - (j - i)`
- `buildings_beach_view(heights)` — der Strand liegt **unten rechts**
  (Spiegelbild): für alle `j < i` gilt `heights[i] >= heights[j] - (i - j)`
- beide liefern die sichtbaren **Indizes aufsteigend**
- Beispiele aus den Abbildungen:
  - `[4, 2, 3, 1]` ~~> Meerblick für alle: `{0, 1, 2, 3}`
  - `[5, 3, 4, 2]` ~~> Strandblick: `{0, 2}`

Der Harness (fertig) liest `S` oder `B` gefolgt von den Höhen
(Abschluss mit einem Nicht-Ziffernzeichen, z. B. `#`; negative Höhen
gelten als 0) und gibt die Indizes leerzeichengetrennt aus.

**Eingabe** (Beispiel):

```
S 4 2 3 1 #
```

**Ausgabe** (Beispiel):

```
0 1 2 3
```

## Hinweise

- Anschauung: Ein hohes Gebäude weiter **hinten** verdeckt nur, wenn
  es seine Höhe **minus den Abstand** immer noch über die Spitze des
  vorderen Gebäudes hinausragt (45°-Diagonale). Genau auf der
  Diagonale zählt noch als "sieht".
- Beide Aufgaben gehen mit **einem** Durchlauf von der jeweiligen
  Seite: Merker für das Maximum von `heights[j] - j` (bzw.
  `heights[j] + j`) mitführen und mit dem aktuellen Wert vergleichen.
  Für Meerblick von rechts nach links laufen und die Indizes am Ende
  umdrehen.
- Keine Gebäude → leerer Vektor (nur Zeilenumbruch).

## Testen

- **In der App:** 🧪 Testen — die Testfälle liegen sichtbar in `tests/`
- **Im Terminal:** `./trainer test pruefung/18`
- **Ausprobieren:** ▶ Starten (App) bzw. `./trainer run pruefung/18`
