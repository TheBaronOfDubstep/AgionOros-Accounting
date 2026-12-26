#pragma once

#include <__safeguards.hxx>
#include "Helpers/ArgumentChainElement.hxx"
#include "Workers/WorkerBase.hxx"

using namespace AgionOros::Helpers;

namespace AgionOros::Workers 
{
    class LedgerWorker : public WorkerBase
    {
        public:
            LedgerWorker(ArgumentChainElement*);
            LedgerWorker(const LedgerWorker&) = delete;
            LedgerWorker& operator=(const LedgerWorker&) = delete;
            int Run() const override;
    };
}