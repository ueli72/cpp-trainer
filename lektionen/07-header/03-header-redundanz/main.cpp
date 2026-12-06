#include <iostream>

// Prototypen - Kopie (REDUNDANZ! Diese Kopie wird gleich ersetzt):
int verdoppeln(int n);
int vervierfachen(int n);

int main() {
    int n;
    std::cin >> n;

    std::cout << "Verdoppelt: " << verdoppeln(n) << "\n";
    std::cout << "Vervierfacht: " << vervierfachen(n) << "\n";

    return 0;
}
