#pragma once

#include <memory>

#include "configurations/IDatabase.h"
#include "configurations/MySqlDatabase.h"
#include "repositories/EntidadeRepository.h"
#include "services/EntidadeService.h"

class AppContext
{
public:
    AppContext();
    ~AppContext();

    std::shared_ptr<EntidadeRepository> getEntidadeRepository() const;
    std::shared_ptr<EntidadeService> getEntidadeService() const;

private:
    std::shared_ptr<IDatabase> database;

    std::shared_ptr<EntidadeRepository> entidadeRepository;

    std::shared_ptr<EntidadeService> entidadeService;
};