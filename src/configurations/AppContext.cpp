#include "configurations/AppContext.h"

AppContext::AppContext()
{
    database = std::make_shared<MySqlDatabase>();

    database->connect();

    entidadeRepository = std::make_shared<EntidadeRepository>(database);

    entidadeService = std::make_shared<EntidadeService>(entidadeRepository);
}

AppContext::~AppContext()
{
    database->disconnect();
}

std::shared_ptr<EntidadeRepository> AppContext::getEntidadeRepository() const
{
    return entidadeRepository;
}

std::shared_ptr<EntidadeService> AppContext::getEntidadeService() const
{
    return entidadeService;
}