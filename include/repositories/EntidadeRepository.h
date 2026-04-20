#pragma once

#include <memory>
#include <vector>
#include "configurations/IDatabase.h"
#include "models/Entidade.h"

class EntidadeRepository
{
public:
    explicit EntidadeRepository(std::shared_ptr<IDatabase> db);

    std::vector<Entidade> findAll() const;

private:
    std::shared_ptr<IDatabase> database;
};