#include "Workers/WorkerBase.hxx"

using namespace AgionOros::Workers;

WorkerBase::WorkerBase(ArgumentChainElement* arguments)
    :   _arguments(arguments)
{
}

WorkerBase::~WorkerBase() = default;