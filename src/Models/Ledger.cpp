#include "__safeguards.hxx"
#include "AgionOros/Accounting/Ledger"

using namespace AgionOros::Accounting;

Ledger::Ledger(long id, std::string name, std::string description, bool is_default)
    : _id(id), _name(name), _description(description), _is_default(is_default)
{ }

std::string Ledger::description(void) const
{
    return this->_description;
}

void Ledger::description(std::string description)
{
    this->_description = description;
}

std::string Ledger::name(void) const
{
    return this->_name;
}

void Ledger::name(std::string name)
{
    this->_name = name;
}

long Ledger::id(void) const
{
    return this->_id;
}

void Ledger::id(long id)
{
    this->_id = id;
}

bool Ledger::is_default(void) const
{
    return this->_is_default;
}

void Ledger::is_default(bool value)
{
    this->_is_default = value;
}