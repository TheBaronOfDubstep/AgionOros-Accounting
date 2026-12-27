#include "__safeguards.hxx"
#include "Helpers/TextHelper.hxx"

using namespace AgionOros::Helpers;

std::string TextHelper::Truncate(std::string text, std::size_t width)
{
    std::size_t characters = 0;
    std::size_t cut = 0;
    for(std::size_t i = 0; i < text.size(); i++)
    {
        if((text[i] & 0xC0) == 0x80)
            continue;
        if(characters == width - 5)
            cut = i;
        characters++;
    }
    if(characters > width)
        text.replace(cut, std::string::npos, "(...)");
    return text;
}
