# Prüfungsfragen 24 — Minesweeper

## Ziel

Das klassische Minesweeper als Prüfungsaufgabe: ein Brett als
`std::vector<std::vector<int>>` mit drei Operationen. Zellwerte:
`-2` = nicht aufgedeckte Mine, `-1` = nicht aufgedeckte leere Zelle,
`0–8` = aufgedeckte Zelle mit Nachbarminen-Zahl, `9` = aufgedeckte Mine.

## Aufgabe

In `tasks.cpp` sind drei Funktionen vorgegeben:

1. `reveal_all_mines(board)` — alle Minen (`-2`) auf `9` setzen
2. `compute_mine_count(board, row, col)` — Anzahl der Minen in den
   **bis zu 8 Nachbarn**; ist die Zelle selbst eine Mine → `9`
3. `play_game_turn(board, row, col)` — ein Zug:
   - Zug auf eine Mine → **alle** Minen aufdecken (Spiel verloren)
   - sonst: Zelle aufdeckt und ihre Nachbarminen-Zahl einträgt; bei
     **0** werden die Nachbarn rekursiv mit aufgedeckt (flood fill)

Der Harness (fertig) liest: Brett (Name `b1`/`b2`/`b3` oder Größe +
Zellen), dann `reveal`/`count`/`turn` (bei count/turn zusätzlich die
Position) und gibt das Brett bzw. die Zahl aus.

**Eingabe** (Beispiel):

```
b1
count
1 2
```

**Ausgabe** (Beispiel):

```
Result = 1
```

## Hinweise

- Nachbarn: `dr`/`dc` von −1 bis 1 — Randzellen über
  `board.rows()`/`board.cols()` absichern (oder `board.at` mit assert).
- Flood fill: nach dem Aufdecken einer 0-Zelle die Funktion für jeden
  noch nicht aufgedeckten (`-1`) Nachbarn aufrufen. Minen (`-2`)
  bleiben dabei liegen; bereits aufgedeckte Zellen überspringen.
- Für count sind die Minen von `b1` eine gute Handkontrolle: dort
  liegt je eine Mine oben mittig und unten rechts.

## Testen

- **In der App:** 🧪 Testen — die Testfälle liegen sichtbar in `tests/`
- **Im Terminal:** `./trainer test pruefung/24`
- **Ausprobieren:** ▶ Starten (App) bzw. `./trainer run pruefung/24`
