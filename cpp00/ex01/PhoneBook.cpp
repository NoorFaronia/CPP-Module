#include "PhoneBook.hpp"

PhoneBook::PhoneBook()
    : numofperson(0), puthere(0)
    {

    }

int is_empty(std::string &str)
{
    for(size_t i = 0; i < str.length(); i++)
    {
        if (!std::isspace(static_cast<unsigned char>(str[i])))
            return 0;
    }
    return (1);
}
int all_num(std::string &number)
{
    if (number.empty())
        return (0);
    for (size_t i = 0; i < number.length(); i++)
    {
        if (!std::isdigit(static_cast<unsigned char>(number[i])))
            return (0);
    }
    return (1);
}
void PhoneBook::add()
{
    std::string name;
    std::cout << "first name : ";
    if (!std::getline(std::cin, name))
        return ;
    while (is_empty(name))
    {
        std::cout << "you entered an empty value, please re-enter it : ";
        if (!std::getline(std::cin, name))
            return ;
    }
    
    std::string last;
    std::cout << "last name : ";
    if (!std::getline(std::cin, last))
        return ;
    while (is_empty(last))
    {
        std::cout << "you entered an empty value, please re-enter it : ";
        if (!std::getline(std::cin, last))
            return ;
    }

    std::string nick;
    std::cout << "nick name : ";
    if (!std::getline(std::cin, nick))
        return ;
    while (is_empty(nick))
    {
        std::cout << "you entered an empty value, please re-enter it : ";
        if (!std::getline(std::cin, nick))
            return ;
    }

    std::string number;
    std::cout << "phone number : ";
    if (!std::getline(std::cin, number))
        return ;
    while (is_empty(number))
    {
        std::cout << "you entered an empty value, please re-enter it : ";
        if (!std::getline(std::cin, number))
            return ;
    }
    while (!all_num(number))
    {
        std::cout << "you entered an empty value, please re-enter it : \n";
        if (!std::getline(std::cin, number))
            return ;
    }
    

    std::string secret;
    std::cout << "darkest secret : ";
    if (!std::getline(std::cin, secret))
        return ;
    while (is_empty(secret))
    {
        std::cout << "you entered an empty value, please re-enter it : ";
        if (!std::getline(std::cin, secret))
            return ;
    }
    
    contact[puthere].setfirstname(name);
    contact[puthere].setlastname(last);
    contact[puthere].setnickname(nick);
    contact[puthere].setphonenumber(number);
    contact[puthere].setdarkestsecret(secret);

    puthere = (puthere + 1) % 8;
    if (numofperson < 8)
        numofperson++;
}

std::string ten(std::string str)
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

void PhoneBook::search()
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
            u = ten(contact[i].getfirstname());
            std::cout << std::setw(10) << std::right << u << "|";
        }
        else
            std::cout << std::setw(10) << std::right << contact[i].getfirstname() << "|";
        if (contact[i].getlastname().length() > 10)
        {
            u = ten(contact[i].getlastname());
            std::cout << std::setw(10) << std::right << u << "|";
        }
        else
            std::cout << std::setw(10) << std::right << contact[i].getlastname() << "|";
        if (contact[i].getnickname().length() > 10)
        {
            u = ten(contact[i].getnickname());
            std::cout << std::setw(10) << std::right << u << "\n";
        }
        else
            std::cout << std::setw(10) << std::right << contact[i].getnickname() << "\n";
    }

    std::string s;
    std::cout << "Enter the index number you would like to search for : ";
    if (!std::getline(std::cin, s))
        return ;
    std::stringstream conv(s);
    int index;
    if (!(conv >> index)) // extraction operator
    {
        std::cout << "this index doesn't exists.\n";
        return ;
    }
    conv >> std::ws;
    if (!conv.eof() || index < 0 || index >= numofperson)
    {
        std::cout << "this index doesn't exists.\n";
        return ;
    }

    std::cout << "First name: " << contact[index].getfirstname() << "\n";
    std::cout << "Last name: " << contact[index].getlastname() << "\n";
    std::cout << "Nickname: " << contact[index].getnickname() << "\n";
    std::cout << "Phone number: " << contact[index].getphonenumber() << "\n";
    std::cout << "Darkest secret: " << contact[index].getdarkestsecret() << "\n";
}
