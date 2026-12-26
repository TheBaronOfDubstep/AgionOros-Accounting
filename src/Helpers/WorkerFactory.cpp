#include "Helpers/WorkerFactory.hxx"
#include "Workers/ledger/LedgerWorker.hxx"
#include "enum/Command.hxx"
#include <unordered_map>
#include <string>
#include <stdexcept>

using namespace AgionOros::Enums;
using namespace AgionOros::Workers;

WorkerBase* AgionOros::Helpers::WorkerFactory::CreateFromArguments(const ArgumentChainElement* arguments)
{
    if(arguments == nullptr)
        throw std::invalid_argument("arguments was null");
    const auto found = commands.find(arguments->value());
    if(found == commands.end())
        return nullptr;
    switch(found->second)
    {
        case Command::Accounts:
            break;
        case Command::Budgets:
            break;
        case Command::Journal:
            break;
        case Command::Ledger:
            return new LedgerWorker(arguments->next());
            break;
        case Command::Posting:
            break;
        default:
            throw std::out_of_range("supplied argument command is invalid");
    }
    return nullptr;
}

std::unordered_map<std::string, Command> WorkerFactory::commands =
{
    { "accounts", Command::Accounts },
    { "budgets", Command::Budgets },
    { "journal", Command::Journal },
    { "ledger", Command::Ledger },
    { "postings", Command::Posting }
};