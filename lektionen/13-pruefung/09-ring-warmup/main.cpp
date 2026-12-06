// ----------------------------------------------------------------------
// NOTE: Du musst den Inhalt dieser Datei höchstwahrscheinlich nicht
//       lesen und verstehen.
// ----------------------------------------------------------------------

#include <cassert>
#include <iostream>
#include <string>
#include "tasks.hpp"

std::string emptyAsText(bool empty) {
  return empty ? "List empty" : "List not empty";
}

bool interactWithUser() {
  CircularLinkedList list;
  std::string op;

  // Befehle einlesen und ausführen, bis der Benutzer das Programm beendet
  while (true) {
    std::cin >> op;
    if (op == "insertAtBegin" || op == "ib") {
      int value;
      std::cin >> value;
      list.insertAtBegin(value);
    }
    else if (op == "insertAtEnd" || op == "ie") {
      int value;
      std::cin >> value;
      list.insertAtEnd(value);
    }
    else if (op == "show" || op == "s") {
      // Liste ausgeben
      std::cout << list << '\n';
    }
    else if (op == "exit" || op == "e") {
      return false;
    }
    else if (op == "exitSafe" || op == "es") {
      return true;
    }

    else {
      std::cout << "Unknown command: " << op << '\n';
    }
  }
}


int main () {
  allocations = 0;
  std::cout << "enter commands, any of \n";
  std::cout << "ib <V> ";
  std::cout << "| ie <V> ";
  std::cout << "| show ";
  std::cout << "| exitSafe ";
  std::cout << "| exit \n";
  bool checkMemory = interactWithUser();

  if (checkMemory && allocations != 0) {
    std::cout << "Memory leak: Your program does not deallocate all "
                "allocated memory" << '\n';
    return 1;
  } else {
    return 0;
  }
}
