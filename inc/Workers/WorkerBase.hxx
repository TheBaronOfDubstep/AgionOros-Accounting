#pragma once

#include "ArgumentChainElement.hxx"

using namespace AgionOros::Helpers;

namespace AgionOros::Accounting::Workers
{
    class WorkerBase
    {
        public:
            virtual ~WorkerBase();

            WorkerBase(const WorkerBase&) = delete;
            WorkerBase& operator=(const WorkerBase&) = delete;

            virtual int Run(ArgumentChainElement* arguments) = 0;

        protected:
            WorkerBase();
    };
}