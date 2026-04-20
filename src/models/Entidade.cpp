#include "models/Entidade.h"

Entidade::Entidade() = default;

Entidade::Entidade(
    unsigned long long id,
    bool ativo,
    std::string nome,
    std::string validade,
    long double valor,
    long double peso)
    : id(id),
      ativo(ativo),
      nome(std::move(nome)),
      validade(std::move(validade)),
      valor(valor),
      peso(peso) {}