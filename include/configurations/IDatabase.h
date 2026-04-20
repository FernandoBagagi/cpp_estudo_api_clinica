#pragma once

#include <memory>
#include <string>
#include <cppconn/resultset.h>

class IDatabase
{
public:
    virtual ~IDatabase() = default;

    virtual void connect() = 0;
    virtual void disconnect() = 0;

    virtual std::unique_ptr<sql::ResultSet> executeQuery(
        const std::string &query) = 0;

    virtual void executeCommand(
        const std::string &command) = 0;
};