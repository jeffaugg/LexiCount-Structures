#ifndef ARVORE_AVL_HPP
#define ARVORE_AVL_HPP

#include "Dicionario.hpp"
#include <vector>
#include <utility>
#include <algorithm>

// DICIONÁRIO usando uma ÁRVORE AVL.
template <typename Chave, typename Valor>
class ArvoreAVL : public Dicionario<Chave, Valor> {
private:
    struct No {
        Chave chave;
        Valor valor;
        int   altura;   // altura da subárvore com raiz neste nó
        No*   esq;
        No*   dir;
        No*   pai;
        No(const Chave& c, const Valor& v, No* p)
            : chave(c), valor(v), altura(1), esq(nullptr), dir(nullptr), pai(p) {}
    };

    No* raiz;
    int  numElementos;
    long comparacoes;
    long rotacoes;

    // Métodos auxiliares
    int altura(No* n) const {
        if (n == nullptr) return 0;
        return n->altura;
    }

    // Fator de balanceamento = altura(esq) - altura(dir).
    // fora de [-1, 1] indica desbalanceamento.
    int fatorBalanceamento(No* n) const {
        if(n == nullptr) return 0;
        return altura(n->esq) - altura(n->dir);
    }

    void atualizarAltura(No* n) {
        n->altura = 1 + std::max(altura(n->esq), altura(n->dir));
    }

    // Rotações
    void rotacaoEsquerda(No* x) {
        rotacoes++;
        No* y = x->dir;
        x->dir = y->esq;
        
        if (y->esq != nullptr) y->esq->pai = x; 
        // se o y tiver um filho na esquerda, o pai dele passa a ser x

        y->pai = x->pai;                       // y assume o lugar de x
        if (x->pai == nullptr)      raiz = y;
        else if (x == x->pai->esq)  x->pai->esq = y;
        else                        x->pai->dir = y;

        y->esq = x;                            // x desce para a esquerda de y
        x->pai = y;

        atualizarAltura(x);                    // x (embaixo) antes de y
        atualizarAltura(y);
    }

    void rotacaoDireita(No* y) {
        rotacoes++;
        No* x = y->esq;
        y->esq = x->dir;
        if (x->dir != nullptr) x->dir->pai = y;

        x->pai = y->pai;                       // x assume o lugar de y
        if (y->pai == nullptr)      raiz = x;
        else if (y == y->pai->esq)  y->pai->esq = x;
        else                        y->pai->dir = x;

        x->dir = y;                            // y desce para a direita de x
        y->pai = x;

        atualizarAltura(y);                    // y (embaixo) antes de x
        atualizarAltura(x);
    }

    // Sobe a partir de "n" até a raiz, atualizando alturas e rotacionando
    // sempre que um nó ficar desbalanceado.
    void rebalancearDesde(No* n) {
        while (n != nullptr) {
            atualizarAltura(n);
            int fb = fatorBalanceamento(n);

            if (fb > 1) {                         // pesado à ESQUERDA
                if (fatorBalanceamento(n->esq) < 0)
                    rotacaoEsquerda(n->esq);      // caso Esquerda-Direita
                rotacaoDireita(n);
            } else if (fb < -1) {                 // pesado à DIREITA
                if (fatorBalanceamento(n->dir) > 0)
                    rotacaoDireita(n->dir);       // caso Direita-Esquerda
                rotacaoEsquerda(n);
            }
            n = n->pai;                           // continua subindo
        }
    }

    // Localiza o nó da chave ou null
    No* encontrarNo(const Chave& chave) {
        No* atual = raiz;
        while (atual != nullptr) {
            comparacoes++;
            if (chave < atual->chave) {
                atual = atual->esq;
            } else {
                comparacoes++;
                if (atual->chave < chave) atual = atual->dir;
                else return atual;                // chaves iguais
            }
        }
        return nullptr;
    }

    No* minimo(No* n) const {
        while (n->esq != nullptr) n = n->esq;
        return n;
    }

public:
    ArvoreAVL() : raiz(nullptr), numElementos(0), comparacoes(0), rotacoes(0) {}

    ~ArvoreAVL() { limpar(); }

    ArvoreAVL(const ArvoreAVL&) = delete;
    ArvoreAVL& operator=(const ArvoreAVL&) = delete;

    // Operações principais
    void inserir(const Chave& chave, const Valor& valor) override {
        if (raiz == nullptr) {
            raiz = new No(chave, valor, nullptr);
            numElementos++;
            return;
        }

        // Desce até achar onde pendurar a nova folha, lembrando o pai e o lado.
        No* atual = raiz;
        No* pai = nullptr;
        bool irParaEsquerda = false;
        while (atual != nullptr) {
            pai = atual;
            comparacoes++;
            if (chave < atual->chave) {
                atual = atual->esq;
                irParaEsquerda = true;
            } else {
                comparacoes++;
                if (atual->chave < chave) {
                    atual = atual->dir;
                    irParaEsquerda = false;
                } else {
                    atual->valor = valor;     // chave já existe: atualiza
                    return;
                }
            }
        }

        No* novo = new No(chave, valor, pai);
        if (irParaEsquerda) pai->esq = novo;
        else                pai->dir = novo;
        numElementos++;

        rebalancearDesde(pai);                // mantém a árvore balanceada
    }

    void atualizar(const Chave& chave, const Valor& valor) override {
        No* n = encontrarNo(chave);
        if (n != nullptr) n->valor = valor;
    }

    Valor* buscar(const Chave& chave) override {
        No* n = encontrarNo(chave);
        return (n == nullptr) ? nullptr : &n->valor;
    }

    bool contem(const Chave& chave) override {
        return encontrarNo(chave) != nullptr;
    }

    void remover(const Chave& chave) override {
        No* n = encontrarNo(chave);
        if (n == nullptr) return;

        // Caso com dois filhos: copia o sucessor (menor da subárvore direita)
        // para "n" e passa a remover fisicamente o sucessor, que tem <= 1 filho.
        if (n->esq != nullptr && n->dir != nullptr) {
            No* suc = minimo(n->dir);
            n->chave = suc->chave;
            n->valor = suc->valor;
            n = suc;
        }

        // Agora "n" tem no máximo um filho.
        No* filho = (n->esq != nullptr) ? n->esq : n->dir;
        No* pai   = n->pai;

        if (filho != nullptr) filho->pai = pai;
        if (pai == nullptr)        raiz = filho;
        else if (pai->esq == n)    pai->esq = filho;
        else                       pai->dir = filho;

        delete n;
        numElementos--;

        rebalancearDesde(pai);
    }

    int tamanho() const override { return numElementos; }

    // Libera todos os nós sem recursão percorre com uma pilha explícita.
    void limpar() override {
        std::vector<No*> pilha;
        if (raiz != nullptr) pilha.push_back(raiz);
        while (!pilha.empty()) {
            No* n = pilha.back();
            pilha.pop_back();
            if (n->esq != nullptr) pilha.push_back(n->esq);
            if (n->dir != nullptr) pilha.push_back(n->dir);
            delete n;
        }
        raiz = nullptr;
        numElementos = 0;
    }

    // Métricas
    long getComparacoes() const override { return comparacoes; }
    long getRotacoes()    const override { return rotacoes; }

    // Percorre os nós em ordem crescente de chave usando os ponteiros "pai"
    // para achar o "sucessor in-order" de cada nó.
    class Iterador {
    private:
        No* atual;
        static No* minimoNo(No* n) {
            while (n != nullptr && n->esq != nullptr) n = n->esq;
            return n;
        }
    public:
        explicit Iterador(No* inicio) : atual(inicio) {}

        std::pair<Chave, Valor> operator*() const {
            return { atual->chave, atual->valor };
        }

        Iterador& operator++() {
            if (atual->dir != nullptr) {
                atual = minimoNo(atual->dir);     // menor da subárvore direita
            } else {
                // sobe enquanto vier "pela direita", o primeiro pai vindo "pela
                // esquerda" é o sucessor (ou nullptr, que marca o fim).
                No* p = atual->pai;
                while (p != nullptr && atual == p->dir) {
                    atual = p;
                    p = p->pai;
                }
                atual = p;
            }
            return *this;
        }

        bool operator!=(const Iterador& outro) const { return atual != outro.atual; }
        bool operator==(const Iterador& outro) const { return atual == outro.atual; }
    };

    Iterador begin() const {
        No* n = raiz;
        while (n != nullptr && n->esq != nullptr) n = n->esq;
        return Iterador(n);
    }
    Iterador end() const { return Iterador(nullptr); }

    std::vector<std::pair<Chave, Valor>> paraVetor() const override {
        std::vector<std::pair<Chave, Valor>> pares;
        pares.reserve(numElementos);
        for (Iterador it = begin(); it != end(); ++it)
            pares.push_back(*it);
        return pares;       // já sai em ordem crescente de chave (in-order)
    }
};

#endif
