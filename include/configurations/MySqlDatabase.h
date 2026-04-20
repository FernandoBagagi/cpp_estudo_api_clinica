#pragma once

#include "configurations/IDatabase.h"
#include <mysql_driver.h>
#include <mysql_connection.h>

class MySqlDatabase : public IDatabase
{
public:
    MySqlDatabase();

    void connect() override;
    void disconnect() override;

    std::unique_ptr<sql::ResultSet> executeQuery(
        const std::string &query) override;

    void executeCommand(
        const std::string &command) override;

private:
    sql::mysql::MySQL_Driver *driver;
    std::unique_ptr<sql::Connection> conn;

    std::string url;
    std::string user;
    std::string password;
    std::string schema;
};