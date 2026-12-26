#include "AgionOros/Accounting/Posting"

using namespace AgionOros::Accounting;

Posting::Posting(long account_id, long journal_id, long ledger_id, int64_t amount, bool consolidated)
    :   _account_id(account_id), 
        _journal_id(journal_id), 
        _ledger_id(ledger_id), 
        _amount(amount), 
        _consolidated(consolidated)
{ }

long Posting::account_id(void) const
{
    return this->_account_id;
}

void Posting::account_id(long account_id)
{
    this->_account_id = account_id;
}

long Posting::journal_id(void) const
{
    return this->_journal_id;
}

void Posting::journal_id(long journal_id)
{
    this->_journal_id = journal_id;
}

long Posting::ledger_id(void) const
{
    return this->_ledger_id;
}

void Posting::ledger_id(long ledger_id)
{
    this->_ledger_id = ledger_id;
}

int64_t Posting::amount(void) const
{
    return this->_amount;
}

void Posting::amount(int64_t amount)
{
    this->_amount = amount;
}

bool Posting::consolidated(void) const
{
    return this->_consolidated;
}

void Posting::consolidated(bool consolidated)
{
    this->_consolidated = consolidated;
}