#include <iostream>
#include <fstream>

int main() {
    std::ifstream arquivo("README.txt");
    std::string palavra;

    if (!arquivo.is_open()) {
        std::cout << "Erro ao abrir o arquivo" << std::endl;
        return 1;
    }

    while(arquivo >> palavra) {
        for(int i = 0; i < palavra.size(); i++) {
            palavra[i] = std::tolower(palavra[i]);
            
            if(std::ispunct(palavra[i]) && palavra[i] != '-') {
                palavra.erase(i, 1);
                i--;
            }
        }

        if(palavra.empty() || palavra == "-") {
            continue;
        }

        std::cout << palavra << std::endl;
    }

    return 0;
}
