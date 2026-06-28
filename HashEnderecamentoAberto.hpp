#ifndef HASH_ENDERECAMENTO_ABERTO_HPP
#define HASH_ENDERECAMENTO_ABERTO_HPP

#include "Dicionario.hpp"
#include <vector>
#include <utility>
#include <functional>

// DICIONÁRIO usando TABELA HASH com ENDEREÇAMENTO ABERTO e SONDAGEM LINEAR.

template <typename Chave, typename Valor>
class HashEnderecamentoAberto : public Dicionario<Chave, Valor> {
private:
    enum Estado { VAZIO, OCUPADO, REMOVIDO };

    struct Slot {
        Chave  chave;
        Valor  valor;
        Estado estado;
        Slot() : estado(VAZIO) {}
    };

    std::vector<Slot> tabela;
    int  numElementos;   // quantos slots estão OCUPADOS
    int  numRemovidos;   // quantos slots estão REMOVIDOS (tombstones)
    long comparacoes;    // comparações de chaves

    static constexpr double FATOR_CARGA_MAXIMO = 0.5;

    std::size_t hashInicial(const Chave& chave) const {
        return std::hash<Chave>{}(chave) % tabela.size();
    }

    // Dobra a capacidade e reinsere apenas os OCUPADOS (descarta tombstones).
    // Garante que sempre exista posição VAZIA, evitando buscas infinitas.
    void redimensionar() {
        std::vector<Slot> antiga = std::move(tabela);
        tabela.assign(antiga.size() * 2, Slot());
        numElementos = 0;
        numRemovidos = 0;

        for (Slot& s : antiga) {
            if (s.estado != OCUPADO) continue;
            std::size_t i = hashInicial(s.chave);
            while (tabela[i].estado == OCUPADO)   // acha o primeiro VAZIO
                i = (i + 1) % tabela.size();
            tabela[i].chave  = s.chave;
            tabela[i].valor  = s.valor;
            tabela[i].estado = OCUPADO;
            numElementos++;
        }
    }

public:
    explicit HashEnderecamentoAberto(std::size_t capacidadeInicial = 8)
        : numElementos(0), numRemovidos(0), comparacoes(0) {
        tabela.assign(capacidadeInicial, Slot());
    }

    void inserir(const Chave& chave, const Valor& valor) override {
        // Considera ocupados + tombstones para decidir crescer.
        if (static_cast<double>(numElementos + numRemovidos + 1) / tabela.size()
                > FATOR_CARGA_MAXIMO)
            redimensionar();

        std::size_t i = hashInicial(chave);
        long primeiroRemovido = -1;          // 1o tombstone reaproveitável, se houver

        while (tabela[i].estado != VAZIO) {
            if (tabela[i].estado == OCUPADO) {
                comparacoes++;
                if (tabela[i].chave == chave) { // chave já existe: atualiza
                    tabela[i].valor = valor;
                    return;
                }
            } else if (primeiroRemovido == -1) {
                primeiroRemovido = static_cast<long>(i);
            }
            i = (i + 1) % tabela.size();
        }

        // Chave nova: usa o tombstone reaproveitável (se houve) ou o VAZIO achado.
        std::size_t destino = (primeiroRemovido != -1)
                              ? static_cast<std::size_t>(primeiroRemovido) : i;
        if (tabela[destino].estado == REMOVIDO) numRemovidos--;
        tabela[destino].chave  = chave;
        tabela[destino].valor  = valor;
        tabela[destino].estado = OCUPADO;
        numElementos++;
    }

    void atualizar(const Chave& chave, const Valor& valor) override {
        Valor* v = buscar(chave);
        if (v != nullptr) *v = valor;
    }

    Valor* buscar(const Chave& chave) override {
        std::size_t i = hashInicial(chave);
        std::size_t percorridos = 0;
        while (tabela[i].estado != VAZIO && percorridos < tabela.size()) {
            if (tabela[i].estado == OCUPADO) {
                comparacoes++;
                if (tabela[i].chave == chave) return &tabela[i].valor;
            }
            i = (i + 1) % tabela.size();
            percorridos++;
        }
        return nullptr;
    }

    void remover(const Chave& chave) override {
        std::size_t i = hashInicial(chave);
        std::size_t percorridos = 0;
        while (tabela[i].estado != VAZIO && percorridos < tabela.size()) {
            if (tabela[i].estado == OCUPADO) {
                comparacoes++;
                if (tabela[i].chave == chave) {
                    tabela[i].estado = REMOVIDO;   // marca como tombstone
                    numElementos--;
                    numRemovidos++;
                    return;
                }
            }
            i = (i + 1) % tabela.size();
            percorridos++;
        }
    }

    bool contem(const Chave& chave) override {
        return buscar(chave) != nullptr;
    }

    int tamanho() const override { return numElementos; }

    void limpar() override {
        for (Slot& s : tabela) s.estado = VAZIO;
        numElementos = 0;
        numRemovidos = 0;
    }

    // Métricas
    long getComparacoes() const override { return comparacoes; }

    // Iterador
    class Iterador {
    private:
        const std::vector<Slot>* tabela;
        std::size_t indice;

        void avancarAteOcupado() {
            while (indice < tabela->size() && (*tabela)[indice].estado != OCUPADO)
                indice++;
        }
    public:
        Iterador(const std::vector<Slot>* t, std::size_t idx)
            : tabela(t), indice(idx) {
            avancarAteOcupado();
        }

        std::pair<Chave, Valor> operator*() const {
            return { (*tabela)[indice].chave, (*tabela)[indice].valor };
        }

        Iterador& operator++() {
            indice++;
            avancarAteOcupado();
            return *this;
        }

        bool operator!=(const Iterador& outro) const { return indice != outro.indice; }
        bool operator==(const Iterador& outro) const { return indice == outro.indice; }
    };

    Iterador begin() const { return Iterador(&tabela, 0); }
    Iterador end()   const { return Iterador(&tabela, tabela.size()); }

    std::vector<std::pair<Chave, Valor>> paraVetor() const override {
        std::vector<std::pair<Chave, Valor>> pares;
        pares.reserve(numElementos);
        for (Iterador it = begin(); it != end(); ++it)
            pares.push_back(*it);
        return pares;
    }
};

#endif
