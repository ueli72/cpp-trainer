#include <iostream>
#include <string>

// Die fuenf Varianten der Originalaufgabe - zum GENAU HINSCHAUEN:
//
//   1:  int         foo(int i)          { return ++i; }
//   2:  int         foo(const int i)    { return ++i; }
//   3:  int         foo(int& i)         { return ++i; }
//   4:  int&        foo(int i)          { return ++i; }
//   5:  const int&  foo(int& i)         { return ++i; }

// TODO: Trage zu jeder Variante deine drei Antworten ein
// (moegliche Werte stehen im README):
//
//   a: "ok" oder "verletzt"
//   b: "definiert", "undefiniert" oder "-"
//   c: Kurzformel oder "-"

const std::string A1_A = "";   // Variante 1 - Constness
const std::string A1_B = "";   // Variante 1 - wohldefiniert?
const std::string A1_C = "";   // Variante 1 - POST

const std::string A2_A = "";   // Variante 2 - Constness
const std::string A2_B = "";   // Variante 2 - wohldefiniert?
const std::string A2_C = "";   // Variante 2 - POST

const std::string A3_A = "";   // Variante 3 - Constness
const std::string A3_B = "";   // Variante 3 - wohldefiniert?
const std::string A3_C = "";   // Variante 3 - POST

const std::string A4_A = "";   // Variante 4 - Constness
const std::string A4_B = "";   // Variante 4 - wohldefiniert?
const std::string A4_C = "";   // Variante 4 - POST

const std::string A5_A = "";   // Variante 5 - Constness
const std::string A5_B = "";   // Variante 5 - wohldefiniert?
const std::string A5_C = "";   // Variante 5 - POST

int main() {
    std::cout << "1: a=" << A1_A << " b=" << A1_B << " c=" << A1_C << "\n";
    std::cout << "2: a=" << A2_A << " b=" << A2_B << " c=" << A2_C << "\n";
    std::cout << "3: a=" << A3_A << " b=" << A3_B << " c=" << A3_C << "\n";
    std::cout << "4: a=" << A4_A << " b=" << A4_B << " c=" << A4_C << "\n";
    std::cout << "5: a=" << A5_A << " b=" << A5_B << " c=" << A5_C << "\n";

    return 0;
}
