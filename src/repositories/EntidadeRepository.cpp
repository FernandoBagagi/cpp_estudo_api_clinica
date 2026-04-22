#include "repositories/EntidadeRepository.h"

EntidadeRepository::EntidadeRepository(std::shared_ptr<IDatabase> db)
    : database(db) {}

std::vector<Entidade> EntidadeRepository::findAll() const
{
    auto resultSet = database->executeQuery("SELECT id, ativo, nome, validade, valor, peso FROM entidade");

    std::vector<Entidade> lista;

    while (resultSet->next())
    {
        Entidade e;
        e.id = resultSet->getUInt64("id");
        e.ativo = resultSet->getBoolean("ativo");
        e.nome = resultSet->getString("nome");
        e.validade = resultSet->getString("validade");
        e.valor = resultSet->getDouble("valor");
        e.peso = resultSet->getDouble("peso");

        lista.push_back(e);
    }

    return lista;
}

std::optional<Entidade> EntidadeRepository::findById(unsigned long long id) const
{

    std::string query = "SELECT id, ativo, nome, validade, valor, peso FROM entidade WHERE id = " + std::to_string(id);

    if (auto resultSet = database->executeQuery(query); resultSet->next())
    {
        Entidade e;
        e.id = resultSet->getUInt64("id");
        e.ativo = resultSet->getBoolean("ativo");
        e.nome = resultSet->getString("nome");
        e.validade = resultSet->getString("validade");
        e.valor = resultSet->getDouble("valor");
        e.peso = resultSet->getDouble("peso");

        return e;
    }

    return std::nullopt;
}

void EntidadeRepository::insert(const Entidade &e) const
{
    std::string cmd = "INSERT INTO entidade (nome, ativo, validade, valor, peso) VALUES ('" +
                      e.nome + "', " +
                      (e.ativo ? "1" : "0") + ", '" +
                      e.validade + "', " +
                      std::to_string(e.valor) + ", " +
                      std::to_string(e.peso) + ")";

    database->executeCommand(cmd);
}

bool EntidadeRepository::existsById(unsigned long long id) const
{
    std::string query = "SELECT 1 FROM entidade WHERE id = " + std::to_string(id) + " LIMIT 1";
    auto res = database->executeQuery(query);
    return (res && res->next());
}

void EntidadeRepository::update(const Entidade &e) const
{
    std::string sql = "UPDATE entidade SET nome = '" + e.nome +
                      "', ativo = " + (e.ativo ? "1" : "0") +
                      ", validade = '" + e.validade +
                      "', valor = " + std::to_string(e.valor) +
                      ", peso = " + std::to_string(e.peso) +
                      " WHERE id = " + std::to_string(e.id);

    database->executeCommand(sql);
}

void EntidadeRepository::deleteById(unsigned long long id) const
{
    std::string sql = "DELETE FROM entidade WHERE id = " + std::to_string(id);
    database->executeCommand(sql);
}
