#include "AgionOros/Accounting/Ledger"

using namespace AgionOros::Accounting;

Ledger::Ledger(long id, std::string name, std::string description)
    : _id(id), _name(name), _description(description)
{ }

std::string Ledger::description(void) const
{
    return this->_description;
}

std::string Ledger::name(void) const
{
    return this->_name;
}

long Ledger::id(void) const
{
    return this->_id;
}