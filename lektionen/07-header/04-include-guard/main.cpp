#include <iostream>
#include "helfer.h"
// TODO 1: aktiviere das naechste Include (main arbeitet direkt mit
// konstanten.h zusammen - sauberer Stil ist, einzubinden, was man nutzt):
// #include "konstanten.h"

int main() {
    int n;
    std::cin >> n;

    std::cout << "Grenze: " << GRENZE << "\n";
    if (istUeberGrenze(n)) {
        std::cout << "ueber der Grenze\n";
    } else {
        std::cout << "innerhalb der Grenze\n";
    }

    return 0;
}
