#include <iostream>
#include <string>

int main()
{
    std::string str = "HI THIS IS BRAIN";
    std::string *stringPTR = &str;
    std::string &stringREF = str;

    // The memory address of the string variable.
    std::cout << &str << std::endl;

    // The memory address held by stringPTR.
    std::cout << stringPTR << std::endl;

    // The memory address held by stringREF.
    std::cout << &stringREF << std::endl;

    // The value of the string variable.
    std::cout << str << std::endl;

    // The value pointed to by stringPTR.
    std::cout << *stringPTR << std::endl;

    // The value pointed to by stringREF.
    std::cout << stringREF << std::endl;
    return (0);
}