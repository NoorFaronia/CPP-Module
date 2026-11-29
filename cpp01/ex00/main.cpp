#include "Zombie.hpp"

int main()
{
    Zombie *zombie;
    randomChump("stackzombie");
    zombie = newZombie("Heapzombie");
    zombie->announce();
    delete zombie;
    return 0;
}