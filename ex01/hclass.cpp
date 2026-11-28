#include "hclass.hpp"

///////////// Contact /////////////

void Contact::setfirstname(const std::string &name)
{
    firstname = name;
}
std::string Contact::getfirstname() const
{
    return (firstname);
}

void Contact::setlastname(const std::string &last)
{
    lastname = last;
}
std::string Contact::getlastname() const
{
    return (lastname);
}

void Contact::setnickname(const std::string &nick)
{
    nickname = nick;
}
std::string Contact::getnickname() const
{
    return (nickname);
}

void Contact::setphonenumber(const std::string &phone)
{
    phonenumber = phone;
}
std::string Contact::getphonenumber() const
{
    return (phonenumber);
}

void Contact::setdarkestsecret(const std::string &secret)
{
    darkestsecret = secret;
}
std::string Contact::getdarkestsecret() const
{
    return (darkestsecret);
}

///////////// PhoneBook /////////////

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
//    if (name.empty() || last.empty() || nick.empty() || number.empty() || secret.empty())
