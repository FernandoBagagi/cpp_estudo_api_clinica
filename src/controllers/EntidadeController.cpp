#include "controllers/EntidadeController.h"

using namespace drogon;

void EntidadeController::findAll(
    [[maybe_unused]] const HttpRequestPtr &req,
    std::function<void(const HttpResponsePtr &)> &&callback)
{
    try
    {
        auto service = context.getEntidadeService();
        auto lista = service->findAll();

        Json::Value jsonArray(Json::arrayValue);
        for (const auto &entidade : lista)
        {
            Json::Value item;
            item["id"] = (Json::UInt64)entidade.id;
            item["ativo"] = entidade.ativo;
            item["nome"] = entidade.nome;
            item["validade"] = entidade.validade;
            item["valor"] = (double)entidade.valor;
            item["peso"] = (double)entidade.peso;

            jsonArray.append(item);
        }

        auto resp = HttpResponse::newHttpJsonResponse(jsonArray);

        auto localCallback = std::move(callback);
        localCallback(resp);
    }
    catch (const std::exception &e)
    {
        Json::Value error;
        error["erro"] = e.what();
        auto resp = HttpResponse::newHttpJsonResponse(error);
        resp->setStatusCode(k500InternalServerError);

        auto localCallback = std::move(callback);
        localCallback(resp);
    }
}

void EntidadeController::findById(
    [[maybe_unused]] const HttpRequestPtr &req,
    std::function<void(const HttpResponsePtr &)> &&callback,
    unsigned long long id)
{
    try
    {
        Json::Value json;
        drogon::HttpResponsePtr resp;
        
        auto service = context.getEntidadeService();
        if (auto entidade = service->findById(id); entidade.has_value())
        {
            json["id"] = (Json::UInt64)entidade.value().id;
            json["ativo"] = entidade.value().ativo;
            json["nome"] = entidade.value().nome;
            json["validade"] = entidade.value().validade;
            json["valor"] = (double)entidade.value().valor;
            json["peso"] = (double)entidade.value().peso;

            resp = HttpResponse::newHttpJsonResponse(json);
        }
        else
        {
            json["erro"] = "Entidade não encontrada";

            resp = HttpResponse::newHttpJsonResponse(json);
            resp->setStatusCode(k404NotFound);
        }

        auto localCallback = std::move(callback);
        localCallback(resp);
    }
    catch (const std::exception &e)
    {
        Json::Value error;
        error["erro"] = e.what();
        auto resp = HttpResponse::newHttpJsonResponse(error);
        resp->setStatusCode(k500InternalServerError);

        auto localCallback = std::move(callback);
        localCallback(resp);
    }
}

void EntidadeController::insert(
    const HttpRequestPtr &req,
    std::function<void(const HttpResponsePtr &)> &&callback)
{
    try
    {
        drogon::HttpResponsePtr resp;
        if (auto jsonBody = req->getJsonObject(); !jsonBody->empty())
        {
            Entidade novaEntidade;
            novaEntidade.nome = (*jsonBody)["nome"].asString();
            novaEntidade.ativo = (*jsonBody)["ativo"].asBool();
            novaEntidade.validade = (*jsonBody)["validade"].asString();
            novaEntidade.valor = (*jsonBody)["valor"].asDouble();
            novaEntidade.peso = (*jsonBody)["peso"].asDouble();

            auto service = context.getEntidadeService();
            service->salvar(novaEntidade);

            Json::Value response;
            response["mensagem"] = "Entidade criada com sucesso!";
            resp = HttpResponse::newHttpJsonResponse(response);
            resp->setStatusCode(k201Created);
        }
        else
        {
            Json::Value response;
            response["erro"] = "Body inválido";
            resp = HttpResponse::newHttpJsonResponse(response);
            resp->setStatusCode(k400BadRequest);
        }

        auto localCallback = std::move(callback);
        localCallback(resp);
    }
    catch (const std::exception &e)
    {
        Json::Value error;
        error["erro"] = e.what();
        auto resp = HttpResponse::newHttpJsonResponse(error);
        resp->setStatusCode(k500InternalServerError);

        auto localCallback = std::move(callback);
        localCallback(resp);
    }
}

void EntidadeController::update(
    [[maybe_unused]] const HttpRequestPtr &req,
    std::function<void(const HttpResponsePtr &)> &&callback,
    unsigned long long id)
{
    try
    {
        drogon::HttpResponsePtr resp;
        if (auto jsonBody = req->getJsonObject(); !jsonBody->empty())
        {
            Entidade entidade;
            entidade.id = id;
            entidade.nome = (*jsonBody)["nome"].asString();
            entidade.ativo = (*jsonBody)["ativo"].asBool();
            entidade.validade = (*jsonBody)["validade"].asString();
            entidade.valor = (*jsonBody)["valor"].asDouble();
            entidade.peso = (*jsonBody)["peso"].asDouble();
            
            auto service = context.getEntidadeService();
            auto entidadeAtualizada = service->update(entidade);

            Json::Value resJson;
            resJson["id"] = (Json::Value::UInt64)entidadeAtualizada.id;
            resJson["ativo"] = entidadeAtualizada.ativo;
            resJson["nome"] = entidadeAtualizada.nome;
            resJson["validade"] = entidadeAtualizada.validade;
            resJson["valor"] = (double)entidadeAtualizada.valor;
            resJson["peso"] = (double)entidadeAtualizada.peso;

            resp = HttpResponse::newHttpJsonResponse(resJson);
        }
        else
        {
            Json::Value response;
            response["erro"] = "Body inválido";
            resp = HttpResponse::newHttpJsonResponse(response);
            resp->setStatusCode(k400BadRequest);
        }

        auto localCallback = std::move(callback);
        localCallback(resp);
    }
    catch (const std::runtime_error &e)
    {
        Json::Value error;
        error["erro"] = e.what();
        auto resp = HttpResponse::newHttpJsonResponse(error);
        resp->setStatusCode(k404NotFound);

        auto localCallback = std::move(callback);
        localCallback(resp);
    }
    catch (const std::exception &e)
    {
        Json::Value error;
        error["erro"] = e.what();
        auto resp = HttpResponse::newHttpJsonResponse(error);
        resp->setStatusCode(k500InternalServerError);

        auto localCallback = std::move(callback);
        localCallback(resp);
    }
}

void EntidadeController::remove(
    [[maybe_unused]] const HttpRequestPtr &req,
    std::function<void(const HttpResponsePtr &)> &&callback,
    unsigned long long id)
{
    try
    {
        auto service = context.getEntidadeService();

        service->deleteById(id);

        auto resp = HttpResponse::newHttpResponse();
        resp->setStatusCode(k204NoContent);

        auto localCallback = std::move(callback);
        localCallback(resp);
    }
    catch (const std::exception &e)
    {
        Json::Value error;
        error["erro"] = e.what();
        auto resp = HttpResponse::newHttpJsonResponse(error);
        resp->setStatusCode(k500InternalServerError);

        auto localCallback = std::move(callback);
        localCallback(resp);
    }
}