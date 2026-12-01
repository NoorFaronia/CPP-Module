#ifndef PHONEBOOK_HPP
#define PHONEBOOK_HPP

#include "Contact.hpp"
#include <sstream> // std::stringstream
#include <iomanip> // setw, right

class PhoneBook
{
    private:
        Contact contact[8];
        int     numofperson;
        int     puthere;
    public:
        void add();
        void search();
        PhoneBook(); // Constructor
};

#endif
