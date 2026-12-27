#include "Workers/WorkerBase.hxx"

using namespace AgionOros::Workers;

WorkerBase::WorkerBase(ArgumentChainElement* arguments, sqlite3* db)
    :   _arguments(arguments), _db(db)
{
}

WorkerBase::~WorkerBase() = default;