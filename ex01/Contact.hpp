#ifndef CONTACT_HPP
#define CONTACT_HPP

#include <iostream>
#include <string>
#include <sstream>
#include <cctype>
#include <iomanip>

class Contact
{
    private:
        std::string firstname;
        std::string lastname;
        std::string nickname;
        std::string phonenumber;
        std::string darkestsecret;
    public:
        void setfirstname(const std::string &name);
        std::string getfirstname() const;

        void setlastname(const std::string &last);
        std::string getlastname() const;

        void setnickname(const std::string &nick);
        std::string getnickname() const;

        void setphonenumber(const std::string &phone);
        std::string getphonenumber() const;

        void setdarkestsecret(const std::string &secret);
        std::string getdarkestsecret() const;
};

#endif
