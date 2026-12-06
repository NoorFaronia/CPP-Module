#include "Zombie.hpp"

//Heap : it's not automatically deleted
Zombie* newZombie( std::string name )
{
    Zombie* zombie = new Zombie(name); //Heap
    return (zombie);
}