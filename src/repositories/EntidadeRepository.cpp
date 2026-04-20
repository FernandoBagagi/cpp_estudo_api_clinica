#include "repositories/EntidadeRepository.h"

EntidadeRepository::EntidadeRepository(std::shared_ptr<IDatabase> db)
    : database(db) {}

std::vector<Entidade> EntidadeRepository::findAll() const
{
    auto res = database->executeQuery("SELECT * FROM entidade");

    std::vector<Entidade> lista;

    while (res->next())
    {
        Entidade e;
        e.id = res->getUInt64("id");
        e.ativo = res->getBoolean("ativo");
        e.nome = res->getString("nome");
        e.validade = res->getString("validade");
        e.valor = res->getDouble("valor");
        e.peso = res->getDouble("peso");

        lista.push_back(e);
    }

    return lista;
}