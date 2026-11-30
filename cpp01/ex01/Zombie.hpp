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
    Zombie(std::string name);
    ~Zombie();
    void setzombiename(std::string zombiename);
    Zombie();
};

Zombie* zombieHorde( int N, std::string name );

#endif