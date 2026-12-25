#pragma once

#include <__safeguards.hxx>
#include "ArgumentChainElement.hxx"
#include "Workers/WorkerBase.hxx"

using namespace AgionOros::Helpers;

namespace AgionOros::Accounting::Workers 
{
    class LedgerWorker : WorkerBase
    {
        private:

        public:
            int Run(ArgumentChainElement*) override;
    };
}