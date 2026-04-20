#pragma once

#include <memory>

#include "configurations/IDatabase.h"
#include "configurations/MySqlDatabase.h"
#include "repositories/EntidadeRepository.h"

class AppContext
{
public:
    AppContext();
    ~AppContext();

    std::shared_ptr<EntidadeRepository> getEntidadeRepository();

private:
    std::shared_ptr<IDatabase> database;

    std::shared_ptr<EntidadeRepository> entidadeRepository;
};