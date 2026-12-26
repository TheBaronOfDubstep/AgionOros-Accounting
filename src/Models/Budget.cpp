#include "__safeguards.hxx"
#include "AgionOros/Accounting/Budget"

using namespace AgionOros::Accounting;

Budget::Budget(long account_id, long ledger_id, int64_t amount)
    : _account_id(account_id), _ledger_id(ledger_id), _amount(amount)
{
}

long Budget::account_id(void) const
{
    return this->_account_id;
}

void Budget::account_id(long account_id)
{
    this->_account_id = account_id;
}

long Budget::ledger_id(void) const
{
    return this->_ledger_id;
}

void Budget::ledger_id(long ledger_id)
{
    this->_ledger_id = ledger_id;
}

int64_t Budget::amount(void) const
{
    return this->_amount;
}

void Budget::amount(int64_t amount)
{
    this->_amount = amount;
}