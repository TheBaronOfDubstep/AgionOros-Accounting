#pragma once

#include "Workers/WorkerBase.hxx"
#include "Helpers/ArgumentChainElement.hxx"
#include "enum/Command.hxx"
#include <string>
#include <unordered_map>

using namespace AgionOros::Helpers;
using namespace AgionOros::Workers;
using namespace AgionOros::Enums;

namespace AgionOros::Helpers
{
    class WorkerFactory
    {
        public:
            static WorkerBase* CreateFromArguments(const ArgumentChainElement*);

        private:
            static std::unordered_map<std::string, Command> commands;
            
    };
}