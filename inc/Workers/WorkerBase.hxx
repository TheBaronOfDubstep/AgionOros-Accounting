#pragma once

#include "Helpers/ArgumentChainElement.hxx"

using namespace AgionOros::Helpers;

namespace AgionOros::Workers
{
    class WorkerBase
    {
        public:
            
            virtual ~WorkerBase();

            WorkerBase(const WorkerBase&) = delete;
            WorkerBase& operator=(const WorkerBase&) = delete;

            virtual int Run() const = 0;
            ArgumentChainElement* arguments(void) const;

        protected:
            WorkerBase(ArgumentChainElement*);
            ArgumentChainElement* _arguments;
            std::string _type;
    };
}