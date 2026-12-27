#pragma once

#include <stdexcept>
#include <utility>
#include <fstream>
#include <sstream>
#include "Helpers/DatabaseHelper.hxx"
#include "__safeguards.hxx"

using namespace AgionOros::Helpers;

using Connection = std::unique_ptr<sqlite3, decltype(&sqlite3_close)>;

DatabaseHelper::DatabaseHelper(Connection db) noexcept
    : _db(std::move(db))
{
    this->accountsSqlFile = ACCOUNTING_SQLDIR "/account.sql";
    this->budgetsSqlFile = ACCOUNTING_SQLDIR "/budget.sql";
    this->journalSqlFile = ACCOUNTING_SQLDIR "/journal.sql";
    this->ledgersSqlFile = ACCOUNTING_SQLDIR "/ledger.sql";
    this->postingSqlFile = ACCOUNTING_SQLDIR "/posting.sql";
    this->seedsSqlFile = ACCOUNTING_SQLDIR "/seeds.sql";
    this->triggersSqlFile = ACCOUNTING_SQLDIR "/triggers.sql";
}

DatabaseHelper* DatabaseHelper::Open(const std::string& username)
{
    const std::string path = ACCOUNTING_DBDIR "/" + username + ".db";

    sqlite3* handle = nullptr;
    const int result = sqlite3_open(path.c_str(), &handle);
    Connection db(handle, &sqlite3_close);

    if (result != SQLITE_OK)
        throw std::runtime_error("Cannot open " + path + ": " + sqlite3_errmsg(db.get()));

    return new DatabaseHelper(std::move(db));
}

int DatabaseHelper::CreateAndPopulateIfEmpty()
{    
    this->RunSqlFile(this->ledgersSqlFile);
    this->RunSqlFile(this->accountsSqlFile);
    this->RunSqlFile(this->journalSqlFile);
    this->RunSqlFile(this->budgetsSqlFile);
    this->RunSqlFile(this->postingSqlFile);
    this->RunSqlFile(this->triggersSqlFile);
    this->RunSqlFile(this->seedsSqlFile);
    return 0;
}

void DatabaseHelper::RunSqlFile(const std::string& path)
{
    std::ifstream file(path);
    if(!file)
        throw std::runtime_error("Cannot read " + path);

    std::stringstream sql;
    sql << file.rdbuf();

    char* error = nullptr;
    if(sqlite3_exec(this->_db.get(), sql.str().c_str(), nullptr, nullptr, &error) != SQLITE_OK)
    {
        const std::string message = path + ": " + (error != nullptr ? error : "unknown error");
        sqlite3_free(error);
        throw std::runtime_error(message);
    }
}

sqlite3* DatabaseHelper::db(void)
{
    return this->_db.get();
}