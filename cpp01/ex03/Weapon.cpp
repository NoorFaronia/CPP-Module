#include "Weapon.hpp"

Weapon::Weapon() :
    type ("")
    {
        
    }

void Weapon::setType(const std::string &type)
{
    this->type = type;
}
std::string Weapon::getType() const
{
    return (type);
}