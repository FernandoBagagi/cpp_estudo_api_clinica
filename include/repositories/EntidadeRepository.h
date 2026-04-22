#pragma once

#include <memory>
#include <vector>
#include <optional>

#include "configurations/IDatabase.h"
#include "models/Entidade.h"

class EntidadeRepository
{
public:
    explicit EntidadeRepository(std::shared_ptr<IDatabase> db);

    std::vector<Entidade> findAll() const;

    std::optional<Entidade> findById(unsigned long long id) const;

    void insert(const Entidade &e) const;

    bool existsById(unsigned long long id) const;

    void update(const Entidade &e) const;

    void deleteById(unsigned long long id) const;

private:
    std::shared_ptr<IDatabase> database;
};