#pragma once

#include <span>
#include <string_view>

namespace AgionOros::Accounting::Workers
{
    class WorkerBase
    {
        public:
            virtual ~WorkerBase() = default;

            WorkerBase(const WorkerBase&) = delete;
            WorkerBase& operator=(const WorkerBase&) = delete;

            virtual int Run(std::span<const std::string_view> arguments) = 0;

        protected:
            WorkerBase() = default;
    };
}