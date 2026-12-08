#include "Zombie.hpp"

int main()
{
    Zombie *zombie;

    randomChump("in Stack");
    std::cout << std::endl;
    zombie = newZombie("in Heap");
    zombie->announce();
    delete zombie;
    
    return 0;
}