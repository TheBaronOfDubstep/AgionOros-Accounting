#include <string>
#include <cstdint>
#include "AgionOros/Accounting/Transaction"

using namespace AgionOros::Accounting;

long Transaction::id(void) const
{
    return this->_id;
}

void Transaction::id(long id)
{
    this->_id = id;
}

int64_t Transaction::amount(void) const
{
    return this->_amount;
}

void Transaction::amount(int64_t amount)
{
    this->_amount = amount;
}

int64_t Transaction::timestamp(void) const
{
    return this->_timestamp;
}

void Transaction::timestamp(int64_t timestamp)
{
    this->_timestamp = timestamp;
}

std::string Transaction::description(void) const
{
    return this->_description;
}

void Transaction::description(std::string description)
{
    this->_description = description;
}

Transaction::Transaction(long id, int64_t amount, int64_t timestamp, std::string description)
    : _id(id), _amount(amount), _timestamp(timestamp), _description(description)
{
    
}