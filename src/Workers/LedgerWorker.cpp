#include "__safeguards.hxx"
#include <unordered_map>
#include <string>
#include "Workers/ledger/LedgerWorker.hxx"
#include "Helpers/TextHelper.hxx"
#include "AgionOros/Accounting/Ledger"
#include <algorithm>
#include <cctype>
#include <format>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <vector>

using namespace AgionOros::Accounting;
using namespace AgionOros::Workers;
using namespace std;

LedgerWorker::LedgerWorker(ArgumentChainElement* arguments, sqlite3* db)
    :   WorkerBase(arguments, db)
{
    this->_type = "Ledger";
    this->_subcommands = 
    {
        { "list", SubCommand::List },
        { "add", SubCommand::Add },
        { "remove", SubCommand::Remove },
        { "default", SubCommand::Default }
    };
}

int LedgerWorker::Run() const
{    
    if(_arguments == nullptr)
        throw std::invalid_argument("ledger needs a subcommand");
    const auto subcommand = _subcommands.find(_arguments->value());    
    if(subcommand == _subcommands.end())
        throw std::invalid_argument("Unknown ledger subcommand: " + _arguments->value());
    switch(subcommand->second)
    {
        case SubCommand::List:
            ListLedgers();
            break;
        case SubCommand::Add:
            AddLedger();
            break;
        case SubCommand::Remove:
            RemoveLedger();
            break;
        case SubCommand::Default:
            SetDefaultLedger();
            break;
        default:
            break;
    }
    return 0;
}

void LedgerWorker::ListLedgers(void) const
{
    sqlite3_stmt* statement = nullptr;
    if(sqlite3_prepare_v2(this->_db, "SELECT id, name, description, is_default FROM ledger ORDER BY name;", -1, &statement, nullptr) != SQLITE_OK)
        throw std::runtime_error(sqlite3_errmsg(this->_db));

    std::vector<std::unique_ptr<Ledger>> ledgers;
    int result;
    while((result = sqlite3_step(statement)) == SQLITE_ROW)
    {
        ledgers.push_back(std::make_unique<Ledger>(
            sqlite3_column_int64(statement, 0),
            reinterpret_cast<const char*>(sqlite3_column_text(statement, 1)),
            reinterpret_cast<const char*>(sqlite3_column_text(statement, 2)),
            sqlite3_column_int(statement, 3) != 0));
    }
    sqlite3_finalize(statement);

    if(result != SQLITE_DONE)
        throw std::runtime_error(sqlite3_errmsg(this->_db));

    cout << std::format("  {:<8} {:<20} Description", "ID", "NAME") << endl;
    for(const auto& ledger : ledgers)
    {
        std::string marker = "  ";
        if(ledger->is_default())
            marker = "* ";

        cout << marker << std::format("{:<8} {:<20} {}",
            ledger->id(),
            TextHelper::Truncate(ledger->name(), 20),
            TextHelper::Truncate(ledger->description(), 30)) << endl;
    }
}

void LedgerWorker::AddLedger(void) const
{
    const auto* name = _arguments->next();
    if(name == nullptr)
        throw std::invalid_argument("ledger add needs a name");

    std::string description;
    if(name->next() != nullptr)
        description = name->next()->value();

    if(sqlite3_exec(this->_db, "BEGIN;", nullptr, nullptr, nullptr) != SQLITE_OK)
        throw std::runtime_error(sqlite3_errmsg(this->_db));

    sqlite3_stmt* statement = nullptr;
    try
    {
        if(sqlite3_prepare_v2(this->_db, "INSERT INTO ledger (name, description) VALUES (?1, ?2);", -1, &statement, nullptr) != SQLITE_OK)
            throw std::runtime_error(sqlite3_errmsg(this->_db));
        if(sqlite3_bind_text(statement, 1, name->value().c_str(), -1, SQLITE_TRANSIENT) != SQLITE_OK)
            throw std::runtime_error(sqlite3_errmsg(this->_db));
        if(sqlite3_bind_text(statement, 2, description.c_str(), -1, SQLITE_TRANSIENT) != SQLITE_OK)
            throw std::runtime_error(sqlite3_errmsg(this->_db));
        if(sqlite3_step(statement) != SQLITE_DONE)
            throw std::runtime_error(sqlite3_errmsg(this->_db));

        sqlite3_finalize(statement);
        statement = nullptr;

        if(sqlite3_exec(this->_db, "COMMIT;", nullptr, nullptr, nullptr) != SQLITE_OK)
            throw std::runtime_error(sqlite3_errmsg(this->_db));
    }
    catch(...)
    {
        sqlite3_finalize(statement);
        sqlite3_exec(this->_db, "ROLLBACK;", nullptr, nullptr, nullptr);
        throw;
    }
}

void LedgerWorker::RemoveLedger(void) const
{
    const auto* id = _arguments->next();
    if(id == nullptr)
        throw std::invalid_argument("ledger remove needs an id");

    if(sqlite3_exec(this->_db, "BEGIN;", nullptr, nullptr, nullptr) != SQLITE_OK)
        throw std::runtime_error(sqlite3_errmsg(this->_db));

    sqlite3_stmt* statement = nullptr;
    try
    {
        if(sqlite3_prepare_v2(this->_db, "DELETE FROM ledger WHERE id = ?1;", -1, &statement, nullptr) != SQLITE_OK)
            throw std::runtime_error(sqlite3_errmsg(this->_db));
        if(sqlite3_bind_text(statement, 1, id->value().c_str(), -1, SQLITE_TRANSIENT) != SQLITE_OK)
            throw std::runtime_error(sqlite3_errmsg(this->_db));
        if(sqlite3_step(statement) != SQLITE_DONE)
            throw std::runtime_error(sqlite3_errmsg(this->_db));
        if(sqlite3_changes(this->_db) == 0)
            throw std::invalid_argument("No ledger with id: " + id->value());

        sqlite3_finalize(statement);
        statement = nullptr;

        if(sqlite3_exec(this->_db, "COMMIT;", nullptr, nullptr, nullptr) != SQLITE_OK)
            throw std::runtime_error(sqlite3_errmsg(this->_db));
    }
    catch(...)
    {
        sqlite3_finalize(statement);
        sqlite3_exec(this->_db, "ROLLBACK;", nullptr, nullptr, nullptr);
        throw;
    }
}

void LedgerWorker::SetDefaultLedger(void) const
{
    const auto* id = _arguments->next();
    if(id == nullptr)
        throw std::invalid_argument("ledger default needs an id");

    if(sqlite3_exec(this->_db, "BEGIN;", nullptr, nullptr, nullptr) != SQLITE_OK)
        throw std::runtime_error(sqlite3_errmsg(this->_db));

    sqlite3_stmt* statement = nullptr;
    try
    {
        if(sqlite3_exec(this->_db, "UPDATE ledger SET is_default = 0 WHERE is_default = 1;", nullptr, nullptr, nullptr) != SQLITE_OK)
            throw std::runtime_error(sqlite3_errmsg(this->_db));
        if(sqlite3_prepare_v2(this->_db, "UPDATE ledger SET is_default = 1 WHERE id = ?1;", -1, &statement, nullptr) != SQLITE_OK)
            throw std::runtime_error(sqlite3_errmsg(this->_db));
        if(sqlite3_bind_text(statement, 1, id->value().c_str(), -1, SQLITE_TRANSIENT) != SQLITE_OK)
            throw std::runtime_error(sqlite3_errmsg(this->_db));
        if(sqlite3_step(statement) != SQLITE_DONE)
            throw std::runtime_error(sqlite3_errmsg(this->_db));
        if(sqlite3_changes(this->_db) == 0)
            throw std::invalid_argument("No ledger with id: " + id->value());

        sqlite3_finalize(statement);
        statement = nullptr;

        if(sqlite3_exec(this->_db, "COMMIT;", nullptr, nullptr, nullptr) != SQLITE_OK)
            throw std::runtime_error(sqlite3_errmsg(this->_db));
    }
    catch(...)
    {
        sqlite3_finalize(statement);
        sqlite3_exec(this->_db, "ROLLBACK;", nullptr, nullptr, nullptr);
        throw;
    }
}