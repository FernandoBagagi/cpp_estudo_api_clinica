#include "configurations/AppContext.h"

AppContext::AppContext() {
    database = std::make_shared<MySqlDatabase>();

    database->connect();
}

AppContext::~AppContext() {
    database->disconnect();
}

std::shared_ptr<EntidadeRepository> AppContext::getEntidadeRepository() {
    if (!entidadeRepository) {
        entidadeRepository = std::make_shared<EntidadeRepository>(database);
    }
    return entidadeRepository;
}