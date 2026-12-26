#include <stdexcept>
#include <utility>
#include "Helpers/DatabaseHelper.hxx"
#include "__safeguards.hxx"

using namespace AgionOros::Helpers;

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

DatabaseHelper DatabaseHelper::Open(const std::string& username)
{
    const std::string path = ACCOUNTING_DBDIR "/" + username + ".db";

    sqlite3* handle = nullptr;
    const int result = sqlite3_open(path.c_str(), &handle);
    Connection db(handle, &sqlite3_close);

    if (result != SQLITE_OK)
        throw std::runtime_error("Cannot open " + path + ": " + sqlite3_errmsg(db.get()));

    return DatabaseHelper(std::move(db));
}

int DatabaseHelper::PopulateIfEmpty()
{
    /* 
    create tables in order:
       - ledger
       - account
       - budget
       - ledger
       - posting
    */

    // create triggers
    return 0;
}