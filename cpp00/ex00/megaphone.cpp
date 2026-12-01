#include <iostream> // cout
#include <string> // std::string
#include <cctype> // toupper
#include <cstring> // strlen

int main(int argc, char **argv)
{
    if (argc < 2)
    {
        std::cout << "* LOUD AND UNBEARABLE FEEDBACK NOISE *" << std::endl;
        return (0);
    }
    std::string sen;
    for( int j = 1; j < argc; j++)
    {
        int len = std::strlen(argv[j]);
        for(int i = 0; i <len; i++)
        {
            sen.push_back(std::toupper(static_cast<unsigned char>(argv[j][i])));
        }
    }
    std::cout << sen <<std::endl;
    return 0;
}











