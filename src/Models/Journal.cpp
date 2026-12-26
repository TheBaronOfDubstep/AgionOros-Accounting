#include "__safeguards.hxx"
#include "AgionOros/Accounting/Journal"

using namespace AgionOros::Accounting;

Journal::Journal(long id, long ledger_id, int64_t timestamp, std::string description, int64_t amount, bool consolidated)
    : _id(id), _ledger_id(ledger_id), _timestamp(timestamp), _description(description), _amount(amount), _consolidated(consolidated)
{
}

long Journal::id(void) const
{
    return this->_id;
}

void Journal::id(long id)
{
    this->_id = id;
}

long Journal::ledger_id(void) const
{
    return this->_ledger_id;
}

void Journal::ledger_id(long ledger_id)
{
    this->_ledger_id = ledger_id;
}

int64_t Journal::timestamp(void) const
{
    return this->_timestamp;
}

void Journal::timestamp(int64_t timestamp)
{
    this->_timestamp = timestamp;
}

std::string Journal::description(void) const
{
    return this->_description;
}

void Journal::description(std::string description)
{
    this->_description = description;
}

int64_t Journal::amount(void) const
{
    return this->_amount;
}

void Journal::amount(int64_t amount)
{
    this->_amount = amount;
}

bool Journal::consolidated(void) const
{
    return this->_consolidated;
}

void Journal::consolidated(bool consolidated)
{
    this->_consolidated = consolidated;
}
