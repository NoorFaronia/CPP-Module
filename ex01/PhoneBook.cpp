#include "PhoneBook.hpp"

PhoneBook::PhoneBook()
    : numofperson(0), puthere(0)
    {

    }

int is_empty(std::string &str)
{
    int empty = 0;
    if (!std::getline(std::cin, str))
        return (0);
    for(size_t i = 0; i < str.length(); i++)
    {
        if (std::isspace(static_cast<unsigned char>(str[i])))
            empty = 1;
        else
        {
            empty = 0;
            return (1);
        }
    }
    while (empty || str.empty())
    {
        std::cout << "you entered an empty value, please re-enter it : ";
        if (!std::getline(std::cin, str))
            return (0);
        empty = true;
        for(size_t i = 0; i < str.length(); i++)
        {
            if (!std::isspace(static_cast<unsigned char>(str[i])))
            {
                empty = 0;
                break ;
            }
        }
    }
    return (1);
}


void PhoneBook::add()
{
    std::string name;
    std::cout << "first name : ";
    if (!is_empty(name))
        return ;
    
    std::string last;
    std::cout << "last name : ";
    if (!is_empty(last))
        return ;

    std::string nick;
    std::cout << "nick name : ";
    if (!is_empty(nick))
        return ;

    std::string number;
    std::cout << "phone number : ";
    if (!is_empty(number))
        return ;

    std::string secret;
    std::cout << "darkest secret : ";
    if (!is_empty(secret))
        return ;
    
    contact[puthere].setfirstname(name);
    contact[puthere].setlastname(last);
    contact[puthere].setnickname(nick);
    contact[puthere].setphonenumber(number);
    contact[puthere].setdarkestsecret(secret);

    puthere = (puthere + 1) % 8;
    if (numofperson < 8)
        numofperson++;
}

std::string is_uper(std::string str)
{
    std::string u;
    char r[11];
    u = str;
    for( int j = 0; j < 9; j++)
    {
        r[j] = u[j];
    }
    r[9] = '.';
    r[10] = '\0';
    return (r);
}

void PhoneBook::search() const
{
    if (numofperson == 0)
    {
        std::cout << "PhoneBook is empty.\n";
        return ;
    }
    std::string u;
    std::cout << "     index|first name| last name|  nickname\n";
    for (int i = 0; i < numofperson; i++)
    {
        std::cout << std::setw(10) << std::right << i << "|";
        if (contact[i].getfirstname().length() > 10)
        {
            u = is_uper(contact[i].getfirstname());
            std::cout << std::setw(10) << std::right << u << "|";
        }
        else
            std::cout << std::setw(10) << std::right << contact[i].getfirstname() << "|";
        if (contact[i].getlastname().length() > 10)
        {
            u = is_uper(contact[i].getlastname());
            std::cout << std::setw(10) << std::right << u << "|";
        }
        else
            std::cout << std::setw(10) << std::right << contact[i].getlastname() << "|";
        if (contact[i].getnickname().length() > 10)
        {
            u = is_uper(contact[i].getnickname());
            std::cout << std::setw(10) << std::right << u << "\n";
        }
        else
            std::cout << std::setw(10) << std::right << contact[i].getnickname() << "\n";
    }
    std::string s;
    std::cout << "Enter the index number you would like to search for : ";
    if (!std::getline(std::cin, s))
        return ;
    std::stringstream ss(s);
    int index;
    if (!(ss >> index) || !ss.eof() || index < 0 || index >= numofperson)
    {
        std::cout << "this index dosn't exists.\n";
        return ;
    }

    std::cout << "First name: " << contact[index].getfirstname() << "\n";
    std::cout << "Last name: " << contact[index].getlastname() << "\n";
    std::cout << "Nickname: " << contact[index].getnickname() << "\n";
    std::cout << "Phone number: " << contact[index].getphonenumber() << "\n";
    std::cout << "Darkest secret: " << contact[index].getdarkestsecret() << "\n";
}
