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
    Zombie(std::string name); //constructor
    ~Zombie(); //destructor
    void setzombiename(std::string zombiename); //setter
    Zombie(); //default constructor
};

Zombie* zombieHorde( int N, std::string name );

#endif