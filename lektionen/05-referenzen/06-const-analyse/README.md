# Referenzen 06 — Const and reference types (Original)

## Ziel

Die Original-Klausuraufgabe „Const and reference types": **fünf
 fast gleiche Funktionen** analysieren und je drei Fragen beantworten.
Es geht nicht ums Tippen von Code, sondern ums **genaue Hinschauen**
auf Parameter- und Rückgabetypen.

## Die fünf Varianten

Alle sehen fast gleich aus — nur die Typen unterscheiden sich:

```cpp
// 1:  int         foo(int i)          { return ++i; }
// 2:  int         foo(const int i)    { return ++i; }
// 3:  int         foo(int& i)         { return ++i; }
// 4:  int&        foo(int i)          { return ++i; }
// 5:  const int&  foo(int& i)         { return ++i; }
```

## Aufgabe

Beantworte zu **jeder Variante** die drei Fragen und trage die
Antworten als Strings in `main.cpp` ein (das Programm gibt dann deinen
„Antwortbogen" aus):

**Frage a — Constness:** Versucht die Funktion, einen `const`-Wert zu
ändern? Das ist ein **Compilerfehler**.
→ `"ok"` (Constness bleibt gewahrt) oder `"verletzt"`

**Frage b — Wohldefiniert?** Sind Rückgabewert **und** Nebeneffekte
wohldefiniert? Vorsicht: Eine Referenz auf eine Variable, die am
Funktionsende stirbt, ist eine **dangling reference**.
→ `"definiert"`, `"undefiniert"` oder `"-"` (entfällt, siehe Frage a)

**Frage c — POST:** Welcher Vertrag beschreibt das Verhalten am
besten? Wähle die Kurzformel aus dieser Liste (bei entfall: `"-"`):

- `liefert i+1 als Kopie`
- `erhoeht i und liefert neuen Wert`
- `erhoeht i und liefert const-Referenz auf i`

**Ausgabe** (Beispiel für den Aufbau — jede Zeile: `N: a=… b=… c=…`):

```
1: a=ok b=definiert c=liefert i+1 als Kopie
2: a=verletzt b=- c=-
3: a=ok b=definiert c=erhoeht i und liefert neuen Wert
4: a=ok b=undefiniert c=-
5: a=ok b=definiert c=erhoeht i und liefert const-Referenz auf i
```

*(Die Ausgabe oben ist nur das **Format** — ob die Antworten stimmen,
weisst du erst nach deiner Analyse. 😉)*

Das Programm braucht **keine Eingabe**.

## Hinweise

- **Call by value** (`int i`): die Funktion arbeitet auf einer **Kopie**.
  Die kopiert zu erhöhen ist harmlos — und die Kopie stirbt am Ende.
- **`const int i`**: derselbe Kopien-Parameter, nur schreibgeschützt.
  Frage: Darf `++i` da überhaupt durch den Compiler?
- **`int& i`**: Parameter ist ein **Alias** auf die Variable des
  Aufrufers — Änderungen überleben den Aufruf.
- **`int&` als Rückgabetyp**: nach dem `return` lebt nur weiter, was
  **nicht im Funktionsrumpf angelegt** wurde.
- **`const int&` als Rückgabetyp**: erlaubt — die Lesbarkeit des
  Rückgabewerts wird eingeschränkt, nicht dessen Existenz.

## Testen

- **In der App:** 🧪 Testen — die Testfälle liegen sichtbar in `tests/`
- **Im Terminal:** `./trainer test referenzen/06`
- **Ausprobieren:** ▶ Starten (App) bzw. `./trainer run referenzen/06`
- Bei roten Tests: **Agent-Tab** („Warum schlägt mein Test fehl?") oder OpenCode im Terminal fragen
