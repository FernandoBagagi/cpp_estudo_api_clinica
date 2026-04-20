#include <memory>
#include <iostream>
#include <iomanip>

#include "configurations/AppContext.h"
#include "configurations/MySqlDatabase.h"
#include "repositories/EntidadeRepository.h"
#include "utils/DoubleUtils.h"

int main()
{
    AppContext context;
    auto entidadeRepository = context.getEntidadeRepository();

    auto lista = entidadeRepository->findAll();

    // cabeçalho
    std::cout << std::left
              << std::setw(5) << "ID"
              << std::setw(10) << "ATIVO"
              << std::setw(15) << "NOME"
              << std::setw(22) << "VALIDADE"
              << std::setw(18) << "VALOR"
              << std::setw(10) << "PESO"
              << "\n";

    std::cout << std::string(80, '-') << "\n";

    // dados
    for (const auto &e : lista)
    {
        std::cout << std::left
                  << std::setw(5) << e.id
                  << std::setw(10) << (e.ativo ? "true" : "false")
                  << std::setw(15) << e.nome
                  << std::setw(22) << e.validade
                  << std::setw(18) << std::fixed << std::setprecision(2) << e.valor
                  << std::setw(10) << DoubleUtils::formatar(e.peso, 5, 3, Arredondamento::HALF_EVEN, true)
                  << std::endl;
    }

    return 0;
}
