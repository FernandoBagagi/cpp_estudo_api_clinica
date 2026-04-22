#include "services/EntidadeService.h"

EntidadeService::EntidadeService(std::shared_ptr<EntidadeRepository> repository)
    : repository(repository) {}

std::vector<Entidade> EntidadeService::findAll() const
{
    // Aqui você poderia filtrar dados, registrar logs, etc.
    return repository->findAll();
}

std::optional<Entidade> EntidadeService::findById(unsigned long long id) const {
    return repository->findById(id);
}

void EntidadeService::salvar(const Entidade &entidade) const
{
    // REGRA DE NEGÓCIO EXEMPLO:
    if (entidade.valor <= 0)
    {
        throw std::invalid_argument("O valor da entidade deve ser maior que zero.");
    }

    if (entidade.nome.empty())
    {
        throw std::invalid_argument("O nome não pode estar vazio.");
    }

    repository->insert(entidade);
}

Entidade EntidadeService::update(const Entidade &entidade) const {
    if (!repository->existsById(entidade.id)) {
        throw std::invalid_argument("Entidade com ID " + std::to_string(entidade.id) + " não encontrada.");
    }

    repository->update(entidade);

    return repository->findById(entidade.id).value(); 
}

void EntidadeService::deleteById(unsigned long long id) const
{
    if (repository->existsById(id))
    {
        repository->deleteById(id);
    }
}