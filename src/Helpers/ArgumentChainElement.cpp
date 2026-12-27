#include "Helpers/ArgumentChainElement.hxx"
#include <string>

using namespace AgionOros::Helpers;

ArgumentChainElement::ArgumentChainElement(std::string value, ArgumentChainElement* next)
    : _value(value), _next(next)
{
}

ArgumentChainElement::~ArgumentChainElement(void)
{
    delete this->_next;
}

ArgumentChainElement* ArgumentChainElement::next(void) const noexcept
{
    return this->_next;
}

std::string ArgumentChainElement::value(void) const
{
    return this->_value;
}