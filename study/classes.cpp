#include <iostream>
#include <string>

class Person
{
    //Attributes (Data Members)
    //هي المعلومات أو البيانات التي يمتلكها الـ Object.
    //public: يمكن الوصول إلى الأعضاء من خارج الكلاس.
    //private: لا يمكن الوصول إليها مباشرة من خارج الكلاس.

    /*
     ما هي Getter و Setter؟
    بما أن age خاص (private)، نحتاج إلى طرق للوصول إليه وتعديله.
    Setter: لتغيير القيمة.
    Getter: للحصول على القيمة.
    */
    private :
        std::string name; //Attribute
        int         age; //Attribute

    //Methods (Member Functions)
    //هي الوظائف أو الأفعال التي يستطيع الـ Object القيام بها.

    public :
    //Person(const std::string &n, int a); is Constructor
    /*
    Constructor لا يمتلك Return Type، حتى void لا نكتبها.
    */
   //Constructor Overloading
    Person();
    Person(const std::string &n, int a);
    //void set_name_age(const std::string &n, int a);
    std::string  get_name() const;
    int  get_age() const;

};

//Parameterized Constructor.
Person::Person(const std::string &n, int a)
    : name (n), age(a)
    {

    }
 //Default Constructor.
Person::Person()
    : name (""), age(0)
    {

    }
/*Person::Person(const std::string &n, int a)
{
    name = n;
    age = a;
}*/

//الرمز :: يسمى Scope Resolution Operator.
//معناه أننا نخبر C++ أن الدالة set_name_age تابعة للكلاس Person.
/*
& بالنسبة إلى std::string، استخدام Reference مفيد لتجنب نسخ النص.
كن بالنسبة إلى int، يمكنك استخدام:
int a
لأن int نوع صغير، وتمريره بالقيمة عادةً أبسط وأكثر ملاءمة.
*/
/*void Person::set_name_age(const std::string &n, int a)
{
    name = n;
    age = a;
}*/


/*
لاحظ وجود const بعد الأقواس.

هذا يعني أن الدالة تتعهد بعدم تغيير بيانات الـ Object.
*/
std::string Person::get_name() const
{
    return (name);
}
int Person::get_age() const
{
    return (age);
}

int main()
{
    Person person1("ahmad", 22);
    Person person2("sara", 25);
    Person p;

    /*person1.set_name_age("ahmad", 22);
    person2.set_name_age("sara", 25);*/

    std::cout << p.get_name() << " --- ";
    std::cout << p.get_age() << std::endl;
    std::cout << person1.get_name() << " --- ";
    std::cout << person1.get_age() << std::endl;
    std::cout << person2.get_name() << " --- ";
    std::cout << person2.get_age() << std::endl;
}