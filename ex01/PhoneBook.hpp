#ifndef PHONEBOOK_HPP
#define PHONEBOOK_HPP

#include "Contact.hpp"

class PhoneBook
{
    private:
        Contact contact[8];
        int     numofperson;
        int     puthere;
    public:
        void add();
        void search() const;
        PhoneBook();
};

#endif
