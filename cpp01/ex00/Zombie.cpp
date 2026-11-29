#include "Zombie.hpp"

void Zombie::announce()
{
    std::cout << name << ":  BraiiiiiiinnnzzzZ..." << std::endl;
}

Zombie::Zombie(std::string zombie_name)
{
    name = zombie_name;
}

Zombie::~Zombie()
{
    std::cout << name << "is destroyed." << std::endl;
}