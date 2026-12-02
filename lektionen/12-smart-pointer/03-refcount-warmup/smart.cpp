#include "smart.h"
#include "tracker.h"

/////////////////////////////////////////////////////////////////////////////
// IMPLEMENTATION
//
// Dies ist ein Referenz-Zähler-Smart-Pointer (wie std::shared_ptr):
// alle Smart-Objekte, die dasselbe tracked-Objekt besitzen, teilen sich
// EINEN gemeinsamen Zähler *count. Sinkt er auf 0, wird das Objekt
// freigegeben.
//
// Invarianten (stehen auch so in smart.h):
//   count != nullptr  →  *count ist die Anzahl Smart-Objekte, die
//                        dasselbe ptr besitzen
//   ptr == nullptr    ⇔  count == nullptr
/////////////////////////////////////////////////////////////////////////////

Smart::Smart() {
  // TODO: leeres Smart — besitzt nichts.
  //   Beide Member auf nullptr setzen (siehe Invariante).
}

Smart::Smart(tracked* t) {
  // TODO: t übernehmen und den Zähler anlegen:
  //   ptr = t; count = new int(1);
  //   Sonderfall: t == nullptr → als leeres Smart anlegen
  //   (Invariante: ptr == nullptr genau dann, wenn count == nullptr).
}

Smart::Smart(const Smart& src) {
  // TODO: KOPIE — beide Member von src übernehmen und den GEMEINSAMEN
  //   Zähler hochzählen (falls src nicht leer ist).
  //   Achtung: nicht den Zähler kopieren (neues int), sondern denselben
  //   benutzen — sonst zählen die Kopien getrennt!
}

Smart::~Smart() {
  // TODO: Besitz aufgeben:
  //   1. falls count != nullptr: Zähler runterzählen
  //   2. fällt er dabei auf 0: tracked-Objekt delete-n UND den
  //      Zähler selbst delete-n (du warst der letzte Besitzer)
}

Smart& Smart::operator=(const Smart& src) {
  // (in dieser Lektion fertig vorgegeben — in Smart Pointer 04
  //  baust du sie selbst!)
  if (this != &src) {
    // zuerst den NEUEN Besitz übernehmen (Zähler hoch),
    // dann den ALTEN freigeben (Zähler runter) — in dieser Reihenfolge
    // ist auch Selbstzuweisung (a = a) ungefährlich.
    if (src.count != nullptr) ++(*src.count);
    if (count != nullptr && --(*count) == 0) {
      delete ptr;
      delete count;
    }
    ptr = src.ptr;
    count = src.count;
  }
  return(*this);
}

tracked& Smart::operator*() {
  return *ptr;
}

const tracked& Smart::operator*() const {
  return *ptr;
}

tracked* Smart::operator->() {
  return ptr;
}

const tracked* Smart::operator->() const {
  return ptr;
}

bool Smart::operator==(const Smart& cmp) const {
  return (ptr == cmp.ptr);
}

bool Smart::operator!=(const Smart& cmp) const {
  return !(*this == cmp);
}

int Smart::get_count() const{
  if (this -> count == nullptr)
    return 0;
  else
    return *(this->count);
}

void your_own_tests() {
  // EXTRA TESTS?
}
