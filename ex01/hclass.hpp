#ifndef HCLASS_HPP
#define HCLASS_HPP

#include <iostream>
#include <string>

class Contact
{
    private:
        std::string firstname;
        std::string lastname;
        std::string nickname;
        std::string phonenumber;
        std::string darkestsecret;
    public:
        void setfirstname(std::string name);
        std::string getfirstname() const;
        void setlastname(std::string lastname);
        std::string getlastname() const;
        void setnickname(std::string nickname);
        std::string getnickname() const;
        void setphonenumber(std::string phonenumber);
        std::string getphonenumber() const;
        void setdarkestsecret(std::string darkestsecret);
        std::string getdarkestsecret() const;
};

#endif
