#include "Contact.hpp"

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
