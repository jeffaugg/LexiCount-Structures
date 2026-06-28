#ifndef HASH_ENCADEAMENTO_HPP
#define HASH_ENCADEAMENTO_HPP

#include "Dicionario.hpp"
#include <vector>
#include <list>
#include <utility>
#include <functional>

// DICIONÁRIO usando TABELA HASH
template <typename Chave, typename Valor>
class HashEncadeamento : public Dicionario<Chave, Valor> {
private:
    using Par   = std::pair<Chave, Valor>;
    using Balde = std::list<Par>;

    std::vector<Balde> tabela;   // vetor de baldes (cada balde é uma lista)
    int  numElementos;           // quantos pares estão guardados
    long comparacoes;            // contador de comparações de chaves

    // Acima deste fator de carga, dobramos a tabela.
    static constexpr double FATOR_CARGA_MAXIMO = 0.75;

    // Converte a chave num índice válido do vetor.
    std::size_t indiceDe(const Chave& chave) const {
        return std::hash<Chave>{}(chave) % tabela.size();
    }

    // Dobra a capacidade e redistribui todos os pares nos novos baldes.
    void redimensionar() {
        std::vector<Balde> antiga = std::move(tabela);
        tabela.assign(antiga.size() * 2, Balde());

        // Reinsere cada par usando o NOVO tamanho da tabela.
        // Não contamos como comparações: é custo interno, não de "montar" a tabela.
        for (Balde& balde : antiga)
            for (Par& par : balde)
                tabela[indiceDe(par.first)].push_back(par);
        // numElementos não muda: continuam os mesmos pares.
    }

public:
    explicit HashEncadeamento(std::size_t capacidadeInicial = 8)
        : numElementos(0), comparacoes(0) {
        tabela.assign(capacidadeInicial, Balde());
    }

    // Operações principais
    void inserir(const Chave& chave, const Valor& valor) override {
        // Se for ultrapassar o limite de carga, cresce antes de inserir.
        if (static_cast<double>(numElementos + 1) / tabela.size() > FATOR_CARGA_MAXIMO)
            redimensionar();

        Balde& balde = tabela[indiceDe(chave)];
        for (Par& par : balde) {
            comparacoes++;
            if (par.first == chave) { // chave já existe: só atualiza o valor
                par.second = valor;
                return;
            }
        }
        balde.push_back({chave, valor}); // chave nova: adiciona no fim do balde
        numElementos++;
    }

    void atualizar(const Chave& chave, const Valor& valor) override {
        Valor* v = buscar(chave);
        if (v != nullptr) *v = valor;
    }

    Valor* buscar(const Chave& chave) override {
        Balde& balde = tabela[indiceDe(chave)];
        for (Par& par : balde) {
            comparacoes++;
            if (par.first == chave) return &par.second;
        }
        return nullptr;
    }

    void remover(const Chave& chave) override {
        Balde& balde = tabela[indiceDe(chave)];
        for (auto it = balde.begin(); it != balde.end(); ++it) {
            comparacoes++;
            if (it->first == chave) {
                balde.erase(it);
                numElementos--;
                return;
            }
        }
    }

    bool contem(const Chave& chave) override {
        return buscar(chave) != nullptr;
    }

    int tamanho() const override {
        return numElementos;
    }

    void limpar() override {
        for (Balde& balde : tabela) balde.clear();
        numElementos = 0;
    }

    // Métricas
    long getComparacoes() const override { return comparacoes; }

    // Iterador
    class Iterador {
    private:
        const std::vector<Balde>* tabela;
        std::size_t indiceBalde;
        typename Balde::const_iterator itLista;

        void avancarAteValido() {
            while (indiceBalde < tabela->size() &&
                   itLista == (*tabela)[indiceBalde].end()) {
                indiceBalde++;
                if (indiceBalde < tabela->size())
                    itLista = (*tabela)[indiceBalde].begin();
            }
        }

    public:
        Iterador(const std::vector<Balde>* t, std::size_t idx)
            : tabela(t), indiceBalde(idx) {
            if (indiceBalde < tabela->size())
                itLista = (*tabela)[indiceBalde].begin();
            avancarAteValido();
        }

        const Par& operator*() const { return *itLista; }

        Iterador& operator++() {
            ++itLista;
            avancarAteValido();
            return *this;
        }

        bool operator!=(const Iterador& outro) const {
            if (indiceBalde != outro.indiceBalde) return true;
            if (indiceBalde >= tabela->size()) return false; // ambos no fim
            return itLista != outro.itLista;
        }
        bool operator==(const Iterador& outro) const { return !(*this != outro); }
    };

    Iterador begin() const { return Iterador(&tabela, 0); }
    Iterador end()   const { return Iterador(&tabela, tabela.size()); }

    std::vector<Par> paraVetor() const override {
        std::vector<Par> pares;
        pares.reserve(numElementos);
        for (Iterador it = begin(); it != end(); ++it)
            pares.push_back(*it);
        return pares;
    }
};

#endif
