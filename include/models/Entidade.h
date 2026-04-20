#pragma once
#include <string>

class Entidade
{
public:
    unsigned long long id;
    bool ativo;
    std::string nome;
    std::string validade;
    long double valor;
    long double peso;

    Entidade();

    Entidade(
        unsigned long long id,
        bool ativo,
        std::string nome,
        std::string validade,
        long double valor,
        long double peso);
};