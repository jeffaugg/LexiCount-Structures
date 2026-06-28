#ifndef ARVORE_RUBRO_NEGRA_HPP
#define ARVORE_RUBRO_NEGRA_HPP

#include "Dicionario.hpp"
#include <vector>
#include <utility>

// DICIONÁRIO usando uma ÁRVORE RUBRO-NEGRA.

template <typename Chave, typename Valor>
class ArvoreRubroNegra : public Dicionario<Chave, Valor> {
private:
    enum Cor { VERMELHO, PRETO };

    struct No {
        Chave chave;
        Valor valor;
        Cor   cor;
        No*   esq;
        No*   dir;
        No*   pai;
        No() : cor(PRETO), esq(nullptr), dir(nullptr), pai(nullptr) {}
        No(const Chave& c, const Valor& v)
            : chave(c), valor(v), cor(VERMELHO),
              esq(nullptr), dir(nullptr), pai(nullptr) {}
    };

    No* nil;    // sentinela: representa qualquer folha vazia (sempre preto)
    No* raiz;
    int  numElementos;
    long comparacoes;
    long rotacoes;

    // Rotações
    void rotacaoEsquerda(No* x) {
        rotacoes++;
        No* y = x->dir;
        x->dir = y->esq;
        if (y->esq != nil) y->esq->pai = x;
        y->pai = x->pai;
        if (x->pai == nil)         raiz = y;
        else if (x == x->pai->esq) x->pai->esq = y;
        else                       x->pai->dir = y;
        y->esq = x;
        x->pai = y;
    }

    void rotacaoDireita(No* x) {
        rotacoes++;
        No* y = x->esq;
        x->esq = y->dir;
        if (y->dir != nil) y->dir->pai = x;
        y->pai = x->pai;
        if (x->pai == nil)         raiz = y;
        else if (x == x->pai->dir) x->pai->dir = y;
        else                       x->pai->esq = y;
        y->dir = x;
        x->pai = y;
    }

    // Após inserir um nó vermelho, pode haver dois vermelhos seguidos (quebra a
    // regra 4).
    void corrigirInsercao(No* z) {
        while (z->pai->cor == VERMELHO) {
            if (z->pai == z->pai->pai->esq) {
                No* tio = z->pai->pai->dir;
                if (tio->cor == VERMELHO) {            // Caso 1: tio vermelho -> recolore
                    z->pai->cor = PRETO;
                    tio->cor = PRETO;
                    z->pai->pai->cor = VERMELHO;
                    z = z->pai->pai;
                } else {
                    if (z == z->pai->dir) {            // Caso 2: vira caso 3
                        z = z->pai;
                        rotacaoEsquerda(z);
                    }
                    z->pai->cor = PRETO;               // Caso 3: recolore e rotaciona
                    z->pai->pai->cor = VERMELHO;
                    rotacaoDireita(z->pai->pai);
                }
            } else {                                   // espelho do caso acima
                No* tio = z->pai->pai->esq;
                if (tio->cor == VERMELHO) {
                    z->pai->cor = PRETO;
                    tio->cor = PRETO;
                    z->pai->pai->cor = VERMELHO;
                    z = z->pai->pai;
                } else {
                    if (z == z->pai->esq) {
                        z = z->pai;
                        rotacaoDireita(z);
                    }
                    z->pai->cor = PRETO;
                    z->pai->pai->cor = VERMELHO;
                    rotacaoEsquerda(z->pai->pai);
                }
            }
        }
        raiz->cor = PRETO;     // garante a regra 2
    }

    // Coloca a subárvore "v" no lugar onde estava "u" .
    void transplantar(No* u, No* v) {
        if (u->pai == nil)         raiz = v;
        else if (u == u->pai->esq) u->pai->esq = v;
        else                       u->pai->dir = v;
        v->pai = u->pai;       // ok mesmo se v == nil (o sentinela aceita pai)
    }

    No* minimo(No* x) const {
        while (x->esq != nil) x = x->esq;
        return x;
    }

    // Após remover um nó preto, um "preto a mais" precisa ser reequilibrado para
    // não quebrar a regra 5.
    void corrigirRemocao(No* x) {
        while (x != raiz && x->cor == PRETO) {
            if (x == x->pai->esq) {
                No* w = x->pai->dir;                   // irmão de x
                if (w->cor == VERMELHO) {              // Caso 1
                    w->cor = PRETO;
                    x->pai->cor = VERMELHO;
                    rotacaoEsquerda(x->pai);
                    w = x->pai->dir;
                }
                if (w->esq->cor == PRETO && w->dir->cor == PRETO) { // Caso 2
                    w->cor = VERMELHO;
                    x = x->pai;
                } else {
                    if (w->dir->cor == PRETO) {        // Caso 3
                        w->esq->cor = PRETO;
                        w->cor = VERMELHO;
                        rotacaoDireita(w);
                        w = x->pai->dir;
                    }
                    w->cor = x->pai->cor;              // Caso 4
                    x->pai->cor = PRETO;
                    w->dir->cor = PRETO;
                    rotacaoEsquerda(x->pai);
                    x = raiz;
                }
            } else {                                   // espelho do caso acima
                No* w = x->pai->esq;
                if (w->cor == VERMELHO) {
                    w->cor = PRETO;
                    x->pai->cor = VERMELHO;
                    rotacaoDireita(x->pai);
                    w = x->pai->esq;
                }
                if (w->dir->cor == PRETO && w->esq->cor == PRETO) {
                    w->cor = VERMELHO;
                    x = x->pai;
                } else {
                    if (w->esq->cor == PRETO) {
                        w->dir->cor = PRETO;
                        w->cor = VERMELHO;
                        rotacaoEsquerda(w);
                        w = x->pai->esq;
                    }
                    w->cor = x->pai->cor;
                    x->pai->cor = PRETO;
                    w->esq->cor = PRETO;
                    rotacaoDireita(x->pai);
                    x = raiz;
                }
            }
        }
        x->cor = PRETO;
    }

    // Localiza o nó da chave.
    No* encontrarNo(const Chave& chave) {
        No* atual = raiz;
        while (atual != nil) {
            comparacoes++;
            if (chave < atual->chave) {
                atual = atual->esq;
            } else {
                comparacoes++;
                if (atual->chave < chave) atual = atual->dir;
                else return atual;
            }
        }
        return nil;
    }

public:
    ArvoreRubroNegra() : numElementos(0), comparacoes(0), rotacoes(0) {
        nil = new No();
        nil->cor = PRETO;
        nil->esq = nil->dir = nil->pai = nil;
        raiz = nil;
    }

    ~ArvoreRubroNegra() {
        limpar();
        delete nil;
    }

    ArvoreRubroNegra(const ArvoreRubroNegra&) = delete;
    ArvoreRubroNegra& operator=(const ArvoreRubroNegra&) = delete;

    // Operações principais
    void inserir(const Chave& chave, const Valor& valor) override {
        No* pai = nil;
        No* atual = raiz;
        bool irParaEsquerda = false;
        while (atual != nil) {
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

        No* z = new No(chave, valor);         // nó novo entra vermelho
        z->pai = pai;
        z->esq = nil;
        z->dir = nil;
        if (pai == nil)          raiz = z;
        else if (irParaEsquerda) pai->esq = z;
        else                     pai->dir = z;
        numElementos++;

        corrigirInsercao(z);
    }

    void atualizar(const Chave& chave, const Valor& valor) override {
        No* n = encontrarNo(chave);
        if (n != nil) n->valor = valor;
    }

    Valor* buscar(const Chave& chave) override {
        No* n = encontrarNo(chave);
        return (n == nil) ? nullptr : &n->valor;
    }

    bool contem(const Chave& chave) override {
        return encontrarNo(chave) != nil;
    }

    void remover(const Chave& chave) override {
        No* z = encontrarNo(chave);
        if (z == nil) return;

        No* y = z;                 // y é o nó que sai (ou o sucessor que se move)
        Cor corOriginalY = y->cor;
        No* x;                     // x ocupa o lugar de y

        if (z->esq == nil) {
            x = z->dir;
            transplantar(z, z->dir);
        } else if (z->dir == nil) {
            x = z->esq;
            transplantar(z, z->esq);
        } else {
            y = minimo(z->dir);    // sucessor: menor da subárvore direita
            corOriginalY = y->cor;
            x = y->dir;
            if (y->pai == z) {
                x->pai = y;        // necessário mesmo quando x == nil
            } else {
                transplantar(y, y->dir);
                y->dir = z->dir;
                y->dir->pai = y;
            }
            transplantar(z, y);
            y->esq = z->esq;
            y->esq->pai = y;
            y->cor = z->cor;
        }

        delete z;
        numElementos--;

        // Se removemos um nó preto, a regra 5 pode ter sido quebrada:
        if (corOriginalY == PRETO)
            corrigirRemocao(x);
    }

    int tamanho() const override { return numElementos; }

    // Libera todos os nós usando uma pilha.
    void limpar() override {
        std::vector<No*> pilha;
        if (raiz != nil) pilha.push_back(raiz);
        while (!pilha.empty()) {
            No* n = pilha.back();
            pilha.pop_back();
            if (n->esq != nil) pilha.push_back(n->esq);
            if (n->dir != nil) pilha.push_back(n->dir);
            delete n;
        }
        raiz = nil;
        numElementos = 0;
    }

    // Métricas
    long getComparacoes() const override { return comparacoes; }
    long getRotacoes()    const override { return rotacoes; }

    // Iterador
    class Iterador {
    private:
        No* atual;
        No* nil;
        static No* minimoNo(No* n, No* nil) {
            while (n != nil && n->esq != nil) n = n->esq;
            return n;
        }
    public:
        Iterador(No* inicio, No* sentinela) : atual(inicio), nil(sentinela) {}

        std::pair<Chave, Valor> operator*() const {
            return { atual->chave, atual->valor };
        }

        Iterador& operator++() {
            if (atual->dir != nil) {
                atual = minimoNo(atual->dir, nil);
            } else {
                No* p = atual->pai;
                while (p != nil && atual == p->dir) {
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
        while (n != nil && n->esq != nil) n = n->esq;
        return Iterador(n, nil);
    }
    Iterador end() const { return Iterador(nil, nil); }

    std::vector<std::pair<Chave, Valor>> paraVetor() const override {
        std::vector<std::pair<Chave, Valor>> pares;
        pares.reserve(numElementos);
        for (Iterador it = begin(); it != end(); ++it)
            pares.push_back(*it);
        return pares;       // já sai em ordem crescente de chave
    }
};

#endif
