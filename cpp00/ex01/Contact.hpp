// Header Guards
#ifndef CONTACT_HPP
#define CONTACT_HPP

#include <iostream> // cout, cin
#include <string> // std::string

class Contact
{
    private:
        std::string firstname;
        std::string lastname;
        std::string nickname;
        std::string phonenumber;
        std::string darkestsecret;
    public: // Encapsul
        void setfirstname(std::string name);
        std::string getfirstname();

        void setlastname(std::string last);
        std::string getlastname();

        void setnickname(std::string nick);
        std::string getnickname();

        void setphonenumber(std::string phone);
        std::string getphonenumber();

        void setdarkestsecret(std::string secret);
        std::string getdarkestsecret();
};

#endif
