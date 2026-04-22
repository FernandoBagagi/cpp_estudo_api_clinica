#include <drogon/drogon.h>
#include <drogon/HttpAppFramework.h>
#include <drogon/HttpResponse.h>
#include <drogon/HttpRequest.h>

using namespace drogon;

int main()
{

    app().registerHandler("/",
                          [](const HttpRequestPtr &,
                             std::function<void(const HttpResponsePtr &)> &&callback)
                          {
                              auto resp = HttpResponse::newHttpResponse();
                              resp->setBody("API funcionando 🚀");

                              auto localCallback = std::move(callback);
                              localCallback(resp);
                          });

    app().addListener("0.0.0.0", 8080).run();
}
