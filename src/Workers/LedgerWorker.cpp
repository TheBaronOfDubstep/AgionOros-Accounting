#include "__safeguards.hxx"
#include <unordered_map>
#include <string>
#include "Workers/ledger/LedgerWorker.hxx"
#include "AgionOros/Accounting/Ledger"
#include <algorithm>
#include <cctype>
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

    cout << "\tID\tNAME\tDescription" << endl;
    for(const auto& ledger : ledgers)
    {
        if(ledger->is_default())
            cout << "*";
        cout << '\t';
        cout << ledger->id() << '\t' << ledger->name() << '\t' << ledger->description() << endl;
    }
}