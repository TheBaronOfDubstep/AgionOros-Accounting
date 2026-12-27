#pragma once

#include "__safeguards.hxx"
#include <cstddef>
#include <string>

namespace AgionOros::Helpers
{
    class TextHelper
    {
        public:
            static std::string Truncate(std::string, std::size_t);
    };
}
