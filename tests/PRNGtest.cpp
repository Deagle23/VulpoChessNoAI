#include "../PRNG.hpp"
#include <iostream>

PRNG rng;

int main() {
    std::cout << rng.getRandomUnsignedInt(0, 895);
}