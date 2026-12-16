#include <iostream>
#include <string>

int main() {
    std::string filename;
    std::cout << "Please enter the file's name (no extension, but it will be .cpp) \n>> ";
    std::cin >> filename;
    std::cout << "\nclang++ -std=c++20 -O3 -o ./bin/" << filename << " " << filename << ".cpp";
}