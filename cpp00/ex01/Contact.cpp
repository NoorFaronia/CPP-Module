#include "Contact.hpp"

// :: : Scope Resolution Operator
void Contact::setfirstname(std::string name)
{
    firstname = name;
}
std::string Contact::getfirstname()
{
    return (firstname);
}

void Contact::setlastname(std::string last)
{
    lastname = last;
}
std::string Contact::getlastname()
{
    return (lastname);
}

void Contact::setnickname(std::string nick)
{
    nickname = nick;
}
std::string Contact::getnickname()
{
    return (nickname);
}

void Contact::setphonenumber(std::string phone)
{
    phonenumber = phone;
}
std::string Contact::getphonenumber()
{
    return (phonenumber);
}

void Contact::setdarkestsecret(std::string secret)
{
    darkestsecret = secret;
}
std::string Contact::getdarkestsecret()
{
    return (darkestsecret);
}
