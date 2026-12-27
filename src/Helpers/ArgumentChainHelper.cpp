#include "__safeguards.hxx"
#include "Helpers/ArgumentChainHelper.hxx"
#include "Helpers/ArgumentChainElement.hxx"

using namespace AgionOros::Helpers;

ArgumentChainElement* ArgumentChainHelper::CreateArgumentChain(int argc, char* argv[])
{
    ArgumentChainElement* current = nullptr;
    ArgumentChainElement* last = nullptr;
    for(int i = argc; i >= 0; i--)
    {
        if(argv[i] == nullptr) // argv is terminated with nullptr element
            continue; 
        if(i == 0) // we have no need for the assembly name
            break;
        current = new ArgumentChainElement(argv[i], last);
        last = current;
    }
    return current;
}