#include "Character.h"
#include <windows.h>


void generateRandomCharacter();

int main() {
    srand(static_cast<unsigned>(time(nullptr)) ^ GetTickCount());

    for (int i = 0; i < 6; ++i) {
        generateRandomCharacter();
        std::cout << "\n--------------------------------------\n";
    }
    return 0;
}
