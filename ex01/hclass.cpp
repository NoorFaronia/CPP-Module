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

void PhoneBook::add()
{
    std::string name;
    std::cout << "first name : ";
    std::getline(std::cin, name);
    contact[puthere].setfirstname(name);
    std::string last;
    std::cout << "last name : ";
    std::getline(std::cin, last);
    contact[puthere].setlastname(last);
    std::string nick;
    std::cout << "nick name : ";
    std::getline(std::cin, nick);
    contact[puthere].setnickname(nick);
    std::string number;
    std::cout << "phone number : ";
    std::getline(std::cin, number);
    contact[puthere].setphonenumber(number);
    std::string secret;
    std::cout << "darkest secret : ";
    std::getline(std::cin, secret);
    contact[puthere].setdarkestsecret(secret);

    bool iss = true;
    for(size_t i = 0; name.length(); i++)
    {
        if (std::isspace(static_cast<unsigned char>(name[i])))
            iss = true;
        else
        {
            iss = false;
            break;
        }
    }
    if (iss == true)
    {
        std::cout << "first name cannot be empty: ";
        std::getline(std::cin, name);
    }
    if (name.empty())
    {
        std::cout << "first name cannot be empty: ";
        std::getline(std::cin, name);
    }
}
//    if (name.empty() || last.empty() || nick.empty() || number.empty() || secret.empty())
