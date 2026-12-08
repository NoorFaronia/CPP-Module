#include "Zombie.hpp"

//Heap : it's not automatically deleted
Zombie* newZombie( std::string name )
{
    Zombie* zombie = new Zombie(); //Heap
    zombie->setzombiename(name);
    return (zombie);
}