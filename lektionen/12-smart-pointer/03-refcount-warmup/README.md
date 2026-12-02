# Smart Pointer 03 — Reference Counting: Vorstufe zu „Smart Pointers"

## Ziel

Wie `std::shared_ptr` (Smart Pointer 01) funktioniert, weißt du jetzt —
hier baust du den Mechanismus **selbst**: einen Referenz-Zähler-Smart-Pointer
als Klasse `Smart`. Die Original-Aufgabe (aus einer Prüfung) ist
**Smart Pointer 04** — dieses Warmup macht die Hälfte davon.

## Idee: ein Zähler pro Objekt

Alle `Smart`-Objekte, die dasselbe `tracked`-Objekt besitzen, teilen
sich **einen** gemeinsamen Zähler `int* count`:

```
b ─┐
   ├─► tracked-Objekt   +   count: int (Wert 2)   ← gemeinsam!
c ─┘
```

- **erzeugen**: Zähler anlegen mit Wert 1
- **kopieren**: denselben Zähler übernehmen und hochzählen
- **zerstören** (Destructor): runterzählen — bei 0: Objekt **und**
  Zähler freigeben (du warst der letzte Besitzer)

## Aufgabe

`smart.h`, `tracker.h`, `tracker.cpp` und `main.cpp` sind fertig.
Du schreibst in `smart.cpp` die vier Kernstücke:

1. `Smart()` — leeres Smart: **beide** Member auf `nullptr`
2. `Smart(tracked* t)` — Objekt übernehmen, Zähler `new int(1)`
   (Sonderfall `t == nullptr`: leeres Smart)
3. `Smart(const Smart& src)` — Kopie: Member übernehmen und den
   **gemeinsamen** Zähler hochzählen (kein neues `int` anlegen!)
4. `~Smart()` — Zähler runterzählen; bei 0: `delete ptr; delete count;`

`operator=` ist in dieser Lektion fertig vorgegeben (in **04** baust du
sie selbst) — du kannst ablesen, in welcher Reihenfolge sie „erst neu
übernehmen, dann alt freigeben" arbeitet.

Der Harness (fertig) druckt die Besitzerzahl an Stationen deines
Programms und am Ende `Remaining objects of class tracked: N` — da
muss **0** stehen, sonst hat dein Destructor geleckt oder zu früh
gelöscht (der Tracker meldet dann auch illegalen Speicherzugriff).

**Ausgabe** (erwartet):

```
count: 0
count: 1
count: 2
count: 1
Remaining objects of class tracked: 0
```

## Hinweise

- **Invarianten** (stehen in `smart.h`): `ptr == nullptr` genau dann,
  wenn `count == nullptr` — beide Member immer zusammen setzen!
- Kopie: `ptr = src.ptr; count = src.count; ++(*count);` — der Zähler
  wird **nicht kopiert**, sondern geteilt (sonst zählen b und c getrennt).
- Destructor: `if (count != nullptr && --(*count) == 0) { delete ptr; delete count; }`
  — `delete` auf ein leeres Smart (count == nullptr) tut **nichts**.
- Warum leakt `Smart(tracked*)` ohne Zähler? Weil zwei Smart auf
  dasselbe Objekt zeigen könnten — der erste Destructor dürfte nicht
  einfach `delete`n (der zweite Besitzer bräuchte das Objekt noch!).
- Der Typ `tracked` (in `tracker.h`) ist wie `node` in der
  Sorted-List-Prüfung ein Listenelement — nur dass sein `next` ein
  `Smart` ist. Für dieses Warmup musst du ihn nicht verstehen.

## Testen

- **In der App:** 🧪 Testen — die Testfälle liegen sichtbar in `tests/`
- **Im Terminal:** `./trainer test smart-pointer/03`
- **Ausprobieren:** ▶ Starten (App) bzw. `./trainer run smart-pointer/03`
- Bei roten Tests: **Agent-Tab** („Warum schlägt mein Test fehl?") oder OpenCode im Terminal fragen
