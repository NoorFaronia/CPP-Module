#ifndef ZOMBIE_HPP
#define ZOMBIE_HPP

#include <iostream>
#include <string>

class Zombie
{
    private:
        std::string name;
    public:
        void announce();
        Zombie(); //default constructor
        ~Zombie(); //destructor
        void setzombiename(std::string zombiename); //setter
};

Zombie* newZombie( std::string name );
void randomChump( std::string name );

#endif