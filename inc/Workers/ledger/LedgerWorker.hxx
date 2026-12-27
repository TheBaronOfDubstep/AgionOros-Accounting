#pragma once

#include "__safeguards.hxx"
#include "Helpers/ArgumentChainElement.hxx"
#include "Workers/WorkerBase.hxx"
#include <sqlite3.h>

using namespace AgionOros::Helpers;
using namespace AgionOros::Enums;

namespace AgionOros::Workers 
{
    class LedgerWorker : public WorkerBase
    {
        private:
            void ListLedgers(void) const;
            void AddLedger(void) const;
            void RemoveLedger(void) const;
            void SetDefaultLedger(void) const;        public:
            LedgerWorker(ArgumentChainElement*, sqlite3*);
            LedgerWorker(const LedgerWorker&) = delete;
            LedgerWorker& operator=(const LedgerWorker&) = delete;
            int Run() const override;
    };
}