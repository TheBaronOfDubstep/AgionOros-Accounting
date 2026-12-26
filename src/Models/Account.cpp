#include "__safeguards.hxx"
#include "AgionOros/Accounting/Account"

using namespace AgionOros::Accounting;

Account::Account(long id, long ledger_id, std::string name, std::string description)
    : _id(id), _ledger_id(ledger_id), _name(name), _description(description)
{
}

long Account::id(void) const
{
    return this->_id;
}

void Account::id(long id)
{
    this->_id = id;
}

long Account::ledger_id(void) const
{
    return this->_ledger_id;
}

void Account::ledger_id(long ledger_id)
{
    this->_ledger_id = ledger_id;
}

std::string Account::name(void) const
{
    return this->_name;
}

void Account::name(std::string name)
{
    this->_name = name;
}

std::string Account::description(void) const
{
    return this->_description;
}

void Account::description(std::string description)
{
    this->_description = description;
}
