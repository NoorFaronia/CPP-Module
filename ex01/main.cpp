#include "Contact.hpp"
#include "PhoneBook.hpp"

int main()
{
    PhoneBook phonebook;
    std::string str;
    while(true)
    {
        std::cout << "What do you need from a phonebook?\n"; 
        std::cout << "ADD, SEARCH or EXIT" << std::endl;
        if (!std::getline(std::cin, str))
        {
            std::cout << "\n";
            break ;
        }
        if (str == "ADD")
        phonebook.add();
        if (str == "SEARCH")
            phonebook.search();
        if (str == "EXIT")
            break ;
    }
    return (0);
}