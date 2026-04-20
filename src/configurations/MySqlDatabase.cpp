#include "configurations/MySqlDatabase.h"
#include <cppconn/statement.h>

MySqlDatabase::MySqlDatabase()
{
    driver = sql::mysql::get_mysql_driver_instance();
    url = "tcp://127.0.0.1:3306";
    user = "root";
    password = "bancodedados";
    schema = "estudo_api_clinica";
}

void MySqlDatabase::connect()
{
    conn = std::unique_ptr<sql::Connection>(
        driver->connect(url, user, password));

    conn->setSchema(schema);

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

std::unique_ptr<sql::ResultSet> MySqlDatabase::executeQuery(
    const std::string &query)
{
    auto stmt = std::unique_ptr<sql::Statement>(conn->createStatement());
    return std::unique_ptr<sql::ResultSet>(
        stmt->executeQuery(query));
}

void MySqlDatabase::executeCommand(
    const std::string &command)
{
    auto stmt = std::unique_ptr<sql::Statement>(conn->createStatement());
    stmt->execute(command);
}