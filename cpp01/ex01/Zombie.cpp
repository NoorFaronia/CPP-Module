#include "Zombie.hpp"

void Zombie::announce()
{
    std::cout << name << ": BraiiiiiiinnnzzzZ..." << std::endl;
}

Zombie::~Zombie()
{
    std::cout << name << " is dead." << std::endl;
}

void Zombie::setzombiename(std::string zombiename)
{
    name = zombiename;
}

// member initialize list
Zombie::Zombie():
    name("empty")
    {
        
    }

