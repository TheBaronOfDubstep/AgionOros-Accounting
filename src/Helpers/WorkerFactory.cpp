#include "Helpers/WorkerFactory.hxx"
#include "Workers/ledger/LedgerWorker.hxx"
#include "enum/Command.hxx"
#include <unordered_map>
#include <sqlite3.h>
#include <string>
#include <stdexcept>
#include <algorithm>
#include <cctype>

using namespace AgionOros::Enums;
using namespace AgionOros::Workers;

WorkerBase* AgionOros::Helpers::WorkerFactory::CreateFromArguments(const ArgumentChainElement* arguments, sqlite3* db)
{
    if(arguments == nullptr)
        throw std::invalid_argument("arguments was null");
    std::string command = arguments->value();
    std::ranges::transform(command, command.begin(), [] (unsigned char c)
    {
        return static_cast<char>(std::tolower(c));
    });
    const auto found = commands.find(command);
    if(found == commands.end())        
        throw std::invalid_argument("Unknown command: " + command);
    switch(found->second)
    {
        case Command::Accounts:
            break;
        case Command::Budgets:
            break;
        case Command::Journal:
            break;
        case Command::Ledger:
            return new LedgerWorker(arguments->next(), db);
        case Command::Posting:
            break;
        default:
            throw std::out_of_range("supplied argument command is invalid");
    }    
    throw std::logic_error(command + " is not implemented");
}

std::unordered_map<std::string, Command> WorkerFactory::commands =
{
    { "accounts", Command::Accounts },
    { "budgets", Command::Budgets },
    { "journal", Command::Journal },
    { "ledger", Command::Ledger },
    { "postings", Command::Posting }
};