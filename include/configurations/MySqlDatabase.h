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

    std::unique_ptr<sql::ResultSet> executeQuery(const std::string &query) override;

    bool executeCommand(const std::string &command) override;

private:
    std::unique_ptr<sql::Connection> conn;
};