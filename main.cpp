#include <memory>
#include <iostream>
#include <iomanip>
#include <sstream>

#include <drogon/drogon.h>

using namespace drogon;

#include "configurations/AppContext.h"
#include "configurations/MySqlDatabase.h"
#include "repositories/EntidadeRepository.h"
#include "utils/DoubleUtils.h"

int main()
{

    app().addListener("0.0.0.0", 8080);

    app().registerHandler("/",
                          [](const HttpRequestPtr &,
                             std::function<void(const HttpResponsePtr &)> &&callback)
                          {
                              auto resp = HttpResponse::newHttpResponse();
                              resp->setBody("API funcionando 🚀");
                              callback(resp);
                          });

    app().registerHandler("/teste-db",
                          [](const HttpRequestPtr &,
                             std::function<void(const HttpResponsePtr &)> &&callback)
                          {
                              try
                              {
                                  AppContext context;
                                  auto entidadeRepository = context.getEntidadeRepository();

                                  auto lista = entidadeRepository->findAll();

                                  std::ostringstream output;

                                  output << "Conexão com MySQL OK 🚀"
                                         << "<br/>"
                                         << "<br/>";

                                  // cabeçalho
                                  output << std::left
                                         << std::setw(5) << "ID"
                                         << std::setw(10) << "ATIVO"
                                         << std::setw(15) << "NOME"
                                         << std::setw(22) << "VALIDADE"
                                         << std::setw(18) << "VALOR"
                                         << std::setw(10) << "PESO"
                                         << "<br/>";

                                  output << std::string(80, '-') << "<br/>";

                                  // dados
                                  for (const auto &e : lista)
                                  {
                                      output << std::left
                                             << std::setw(5) << e.id
                                             << std::setw(10) << (e.ativo ? "true" : "false")
                                             << std::setw(15) << e.nome
                                             << std::setw(22) << e.validade
                                             << std::setw(18) << std::fixed << std::setprecision(2) << e.valor
                                             << std::setw(10) << DoubleUtils::formatar(e.peso, 5, 3, Arredondamento::HALF_EVEN, true)
                                             << "<br/>";
                                  }

                                  auto resp = HttpResponse::newHttpResponse();
                                  resp->setBody(output.str());
                                  callback(resp);
                              }
                              catch (const std::exception &e)
                              {
                                  auto resp = HttpResponse::newHttpResponse();
                                  resp->setStatusCode(k500InternalServerError);
                                  resp->setBody(std::string("Erro: ") + e.what());
                                  callback(resp);
                              }
                          });

    app().run();
}
