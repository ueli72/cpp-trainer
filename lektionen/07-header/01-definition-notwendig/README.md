# Header 01 — Warum die Reihenfolge zählt

## Ziel

Der Compiler liest die Datei **von oben nach unten**. Beim Aufruf einer
Funktion muss er sie schon **kennen** (deklariert) — sonst bricht er
ab. Genau diese Notwendigkeit erlebst du hier am eigenen Compiler-
fehler.

## Aufgabe — in drei Schritten

Das Skelett kompiliert **absichtlich nicht**. Das ist Teil der
Aufgabe:

1. **Bauen und Fehler lesen:** `./trainer build header/01` — lies die
   Fehlermeldung. Welche Funktion fehlt dem Compiler an welcher Stelle?
2. **Umordnen hilft nicht:** Versuch's im Kopf — `istGerade` ruft
   `istUngerade` auf und **umgekehrt**. Welche der beiden auch immer
   oben steht: die andere ist noch nicht deklariert. Es gibt **keine**
   Reihenfolge, die das auflöst.
3. **Prototypen ergänzen:** Schreibe **über** beiden Funktionen die
   Deklarationen (mit Semikolon, ohne Rumpf):

   ```cpp
   bool istGerade(int n);
   bool istUngerade(int n);
   ```

Danach kompiliert das Programm — die Tests laufen.

**Eingabe** (Beispiel):

```
10
```

**Ausgabe** (Beispiel):

```
n ist gerade
Nachfolger: 11
```

## Hinweise

- **Deklaration** (Prototyp): `bool istGerade(int n);` — Vertrag mit
  Semikolon, „so gibt es mich". **Definition**: dieselbe Zeile mit
  `{ ... }`-Rumpf — die eigentliche Umsetzung.
- Die gegenseitigen Aufrufe zählen `n` Schritt für Schritt Richtung 0
  herunter — dadurch terminieren sie (für `n >= 0`; das ist die PRE-
  Bedingung).
- Merksatz: **Der Aufruf braucht die Deklaration, der Linker die
  Definition.**

## Testen

- **In der App:** 🧪 Testen — die Testfälle liegen sichtbar in `tests/`
- **Im Terminal:** `./trainer test header/01`
- **Ausprobieren:** ▶ Starten (App) bzw. `./trainer run header/01`
- Bei roten Tests: **Agent-Tab** („Warum schlägt mein Test fehl?") oder OpenCode im Terminal fragen
