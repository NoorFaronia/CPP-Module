#include "Zombie.hpp"

//Stack : it's automatically deleted
void randomChump( std::string name )
{
    Zombie zombie; //Stack 
    zombie.setzombiename(name);
    zombie.announce();
}