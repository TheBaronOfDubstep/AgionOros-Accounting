#pragma once

#include "__safeguards.hxx"
#include <string>

namespace AgionOros::Helpers
{
    class ArgumentChainElement 
    {
        private:
            std::string _value;
            ArgumentChainElement* _next;
        public:
            ArgumentChainElement(std::string, ArgumentChainElement*);
            ~ArgumentChainElement(void);            
            ArgumentChainElement(const ArgumentChainElement&) = delete;
            ArgumentChainElement& operator=(const ArgumentChainElement&) = delete;

            std::string value(void) const;
            ArgumentChainElement* next(void) const noexcept;
    };
}