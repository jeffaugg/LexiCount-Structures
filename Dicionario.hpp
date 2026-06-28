#ifndef DICIONARIO_HPP
#define DICIONARIO_HPP

#include <vector>
#include <utility>

// Classe base abstrata de um DICIONÁRIO
template <typename Chave, typename Valor>
class Dicionario {
public:

    virtual void inserir(const Chave& chave, const Valor& valor) = 0;

    virtual void atualizar(const Chave& chave, const Valor& valor) = 0;

    virtual Valor* buscar(const Chave& chave) = 0;

    virtual void remover(const Chave& chave) = 0;

    virtual bool contem(const Chave& chave) = 0;

    virtual int tamanho() const = 0;

    virtual void limpar() = 0;

    virtual std::vector<std::pair<Chave, Valor>> paraVetor() const = 0;

    virtual long getComparacoes() const = 0;

    virtual long getRotacoes() const { return 0; }

    virtual ~Dicionario() {}
};

#endif
