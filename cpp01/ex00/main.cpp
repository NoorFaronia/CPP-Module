#include "Zombie.hpp"

int main()
{
    Zombie *zombie;

    randomChump("in Stack");
    
    zombie = newZombie("in Heap");
    zombie->announce();
    delete zombie;
    
    return 0;
}