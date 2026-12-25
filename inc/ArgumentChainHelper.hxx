#pragma once 

#include "__safeguards.hxx"
#include "ArgumentChainElement.hxx"

namespace AgionOros::Helpers 
{
    class ArgumentChainHelper
    {
        public:
            static ArgumentChainElement* CreateArgumentChain(int, char*[]);
    };
}