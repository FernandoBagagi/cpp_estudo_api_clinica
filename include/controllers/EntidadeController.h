#pragma once

#include <drogon/HttpController.h>
#include "configurations/AppContext.h"

// A herança do HttpController faz o Drogon registrar essa classe automaticamente
class EntidadeController : public drogon::HttpController<EntidadeController>
{
public:
    METHOD_LIST_BEGIN
    ADD_METHOD_TO(EntidadeController::findAll, "/api/entidades", drogon::Get);
    ADD_METHOD_TO(EntidadeController::findById, "/api/entidades/{1}", drogon::Get);
    ADD_METHOD_TO(EntidadeController::insert, "/api/entidades", drogon::Post);
    ADD_METHOD_TO(EntidadeController::update, "/api/entidades/{1}", drogon::Put);
    ADD_METHOD_TO(EntidadeController::remove, "/api/entidades/{1}", drogon::Delete);
    METHOD_LIST_END

    // Assinaturas dos métodos
    // O {1} na rota indica um parâmetro, que é passado no final da assinatura
    void findAll(const drogon::HttpRequestPtr &req,
                 std::function<void(const drogon::HttpResponsePtr &)> &&callback);

    void findById(const drogon::HttpRequestPtr &req,
                  std::function<void(const drogon::HttpResponsePtr &)> &&callback,
                  unsigned long long id);

    void insert(const drogon::HttpRequestPtr &req,
                std::function<void(const drogon::HttpResponsePtr &)> &&callback);

    void update(const drogon::HttpRequestPtr &req,
                std::function<void(const drogon::HttpResponsePtr &)> &&callback,
                unsigned long long id);

    void remove(const drogon::HttpRequestPtr &req,
                std::function<void(const drogon::HttpResponsePtr &)> &&callback,
                unsigned long long id);

private:
    // REUTILIZAÇÃO DE RECURSOS:
    // O Drogon instancia os controllers apenas uma vez (como Singletons).
    // Deixando o AppContext como membro, a conexão é aberta na instanciação
    // e é reutilizada para todas as requisições que chegarem neste controller!
    AppContext context;
};