#pragma once

#include <memory>
#include <vector>
#include <stdexcept>

#include "models/Entidade.h"
#include "repositories/EntidadeRepository.h"

class EntidadeService
{
public:
    explicit EntidadeService(std::shared_ptr<EntidadeRepository> repository);

    std::vector<Entidade> findAll() const;

    std::optional<Entidade> findById(unsigned long long id) const;

    void salvar(const Entidade &entidade) const;

    Entidade update(const Entidade &e) const;

    void deleteById(unsigned long long id) const;

private:
    std::shared_ptr<EntidadeRepository> repository;
};