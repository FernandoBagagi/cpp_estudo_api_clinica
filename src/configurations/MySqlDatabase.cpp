#include "configurations/MySqlDatabase.h"
#include <cppconn/statement.h>

MySqlDatabase::MySqlDatabase() = default;

void MySqlDatabase::connect()
{
    auto driver = sql::mysql::get_mysql_driver_instance();

    auto sqlConnection = driver->connect(
        "tcp://127.0.0.1:3306",
        "root",
        "bancodedados");

    conn = std::unique_ptr<sql::Connection>(sqlConnection);

    conn->setSchema("estudo_api_clinica");

    auto stmt = std::unique_ptr<sql::Statement>(conn->createStatement());
    stmt->execute("SET time_zone = '-03:00'");
}

void MySqlDatabase::disconnect()
{
    if (conn && !conn->isClosed())
    {
        conn->close();
    }
}

std::unique_ptr<sql::ResultSet> MySqlDatabase::executeQuery(const std::string &query)
{
    auto stmt = std::unique_ptr<sql::Statement>(conn->createStatement());
    return std::unique_ptr<sql::ResultSet>(stmt->executeQuery(query));
}

bool MySqlDatabase::executeCommand(const std::string &command)
{
    auto stmt = std::unique_ptr<sql::Statement>(conn->createStatement());
    return stmt->execute(command);
}