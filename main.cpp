#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <utility>
#include <algorithm>
#include <chrono>
#include <cctype>

#include "Dicionario.hpp"
#include "ArvoreAVL.hpp"
#include "ArvoreRubroNegra.hpp"
#include "HashEncadeamento.hpp"
#include "HashEnderecamentoAberto.hpp"


// Mostra como usar o programa.
void mostrarAjuda(const char* nomePrograma) {
    std::cout << "Uso: " << nomePrograma << " <estrutura> <arquivo.txt> [saida.csv]\n\n";
    std::cout << "Estruturas disponiveis:\n";
    std::cout << "  avl          Arvore AVL\n";
    std::cout << "  rb           Arvore Rubro-Negra\n";
    std::cout << "  hash_enc     Tabela hash (encadeamento exterior)\n";
    std::cout << "  hash_aberto  Tabela hash (enderecamento aberto / sondagem linear)\n\n";
    std::cout << "Se [saida.csv] for omitido, usa 'frequencias.csv'.\n";
    std::cout << "Exemplo: " << nomePrograma << " avl README.txt resultado.csv\n";
}

Dicionario<std::string, int>* criarDicionario(const std::string& nome) {
    if (nome == "avl")         return new ArvoreAVL<std::string, int>();
    if (nome == "rb")          return new ArvoreRubroNegra<std::string, int>();
    if (nome == "hash_enc")    return new HashEncadeamento<std::string, int>();
    if (nome == "hash_aberto") return new HashEnderecamentoAberto<std::string, int>();
    return nullptr;
}

// std::ispunct nao reconhece. A gente trata na mao pra descartar junto
// com a pontuacao normal.
static const std::vector<std::string> PONTUACAO_UTF8 = {
    "—",
    "–",
    "…",
    "“",
    "”",
    "‘",
    "’",
    "«",
    "»" 
};

/*
 *  converte letras para minusculas
 *  descarta sinais de pontuacao, incluindo os UTF-8 da lista acima
 *  mantem o hifen "-", mas remove os das pontas preservando os internos, para que "mostra-lo" continue uma unica palavra.
 */
std::string limparPalavra(const std::string& original) {
    std::string limpa;
    std::size_t i = 0;
    while (i < original.size()) {
        unsigned char uc = static_cast<unsigned char>(original[i]);

        if (uc < 0x80) {                                // bytes 0..127 (de 128 p/ cima é UTF-8 multibyte)
            if (uc == '-')              limpa.push_back('-');
            else if (!std::ispunct(uc))  {
                limpa.push_back(static_cast<char>(std::tolower(uc)));
            }
            i++;
        } else {
            bool ehPontuacao = false;
            for (const std::string& p : PONTUACAO_UTF8) {
                if (original.compare(i, p.size(), p) == 0) {
                    i += p.size();                      // pula a pontuacao inteira
                    ehPontuacao = true;
                    break;
                }
            }
            if (!ehPontuacao) {
                limpa.push_back(original[i]);           // byte de letra acentuada
                i++;
            }
        }
    }

    // Remove hifens do inicio e do fim (mantendo os internos).
    std::size_t inicio = 0;
    while (inicio < limpa.size() && limpa[inicio] == '-') inicio++;
    std::size_t fim = limpa.size();
    while (fim > inicio && limpa[fim - 1] == '-') fim--;

    return limpa.substr(inicio, fim - inicio);
}

int main(int argc, char* argv[]) {
    // Ajuda explicita.
    if (argc >= 2 && std::string(argv[1]) == "--help") {
        mostrarAjuda(argv[0]);
        return 0;
    }
    // Precisamos de pelo menos: programa + estrutura + arquivo.
    if (argc < 3) {
        std::cerr << "Erro: argumentos insuficientes.\n\n";
        mostrarAjuda(argv[0]);
        return 1;
    }

    std::string nomeEstrutura  = argv[1];
    std::string arquivoEntrada = argv[2];
    std::string arquivoSaida   = (argc >= 4) ? argv[3] : "frequencias.csv";

    Dicionario<std::string, int>* dic = criarDicionario(nomeEstrutura);
    if (dic == nullptr) {
        std::cerr << "Erro: estrutura '" << nomeEstrutura << "' desconhecida.\n\n";
        mostrarAjuda(argv[0]);
        return 1;
    }

    std::ifstream entrada(arquivoEntrada);
    if (!entrada.is_open()) {
        std::cerr << "Erro ao abrir o arquivo: " << arquivoEntrada << "\n";
        delete dic;
        return 1;
    }

    // Montagem da tabela de frequencias
    long totalPalavras = 0;
    auto inicio = std::chrono::high_resolution_clock::now(); // marca o tempo de inicio da contagem

    std::string token;
    while (entrada >> token) {
        std::string palavra = limparPalavra(token);
        if (palavra.empty()) continue;
        totalPalavras++;

        int* freq = dic->buscar(palavra);
        if (freq == nullptr) dic->inserir(palavra, 1); // primeira ocorrencia
        else                 (*freq)++;                // ja existia: soma 1
    }

    auto fim = std::chrono::high_resolution_clock::now(); // marca o tempo de fim da contagem
    double tempoMs = std::chrono::duration<double, std::milli>(fim - inicio).count();
    entrada.close();

    // Geracao do CSV em ordem alfabetica
    std::vector<std::pair<std::string, int>> pares = dic->paraVetor();
    std::sort(pares.begin(), pares.end(),
              [](const std::pair<std::string, int>& a,
                 const std::pair<std::string, int>& b) {
                  return a.first < b.first;
              });

    std::ofstream saida(arquivoSaida);
    if (!saida.is_open()) {
        std::cerr << "Erro ao criar o arquivo de saida: " << arquivoSaida << "\n";
        delete dic;
        return 1;
    }
    saida << "palavra,frequencia\n";
    for (const auto& par : pares)
        saida << par.first << "," << par.second << "\n";
    saida.close();

    std::cout << "Estrutura .............. " << nomeEstrutura << "\n";
    std::cout << "Arquivo de entrada ..... " << arquivoEntrada << "\n";
    std::cout << "Arquivo de saida ....... " << arquivoSaida << "\n";
    std::cout << "Palavras lidas ......... " << totalPalavras << "\n";
    std::cout << "Palavras distintas ..... " << dic->tamanho() << "\n";
    std::cout << "Comparacoes de chaves .. " << dic->getComparacoes() << "\n";
    std::cout << "Rotacoes ............... " << dic->getRotacoes() << "\n";
    std::cout << "Tempo de montagem ...... " << tempoMs << " ms\n";

    delete dic;
    return 0;
}
