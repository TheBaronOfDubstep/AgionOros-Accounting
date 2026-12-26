#include "__safeguards.hxx"
#include "Workers/ledger/LedgerWorker.hxx"

using namespace AgionOros::Workers;

LedgerWorker::LedgerWorker(ArgumentChainElement* arguments)
    :   WorkerBase(arguments)
{
    this->_type = "Ledger";
}

int LedgerWorker::Run() const
{
    return 0;
}