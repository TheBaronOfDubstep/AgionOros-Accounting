#pragma once

#include "Helpers/ArgumentChainElement.hxx"
#include "enum/SubCommand.hxx"
#include <unordered_map>
#include <sqlite3.h>

using namespace AgionOros::Helpers;
using namespace AgionOros::Enums;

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
            WorkerBase(ArgumentChainElement*, sqlite3*);
            ArgumentChainElement* _arguments;
            std::string _type;
            std::unordered_map<std::string, SubCommand> _subcommands;
            sqlite3* _db;
    };
}