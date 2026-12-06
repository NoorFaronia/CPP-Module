#include <iostream>
#include <string>
#include <sstream>
#include <fstream>

int err_msg(const std::string &str)
{
    std::cerr << str << std::endl;
    return (1);
}

int main(int argc, char **argv)
{
    if (argc != 4)
        return (err_msg("the input must be ./Sed_is_for_losers filename s1 s2"));

    std::string filename = argv[1];
    std::string s1 = argv[2];
    std::string s2 = argv[3];

    size_t lens1 = s1.length();
    if (!lens1)
        return (err_msg("s1 is empty"));

    std::ifstream readingfile(filename.c_str());
    if (!readingfile)
        return (err_msg("you cannot read from the file"));
    readingfile.peek();
    if(readingfile.bad() || (readingfile.fail() && !readingfile.eof()))//note
        return (err_msg("reading file failed."));
    readingfile.clear();

    std::string replacefilename = filename + ".replace";
    std::ofstream writingfile(replacefilename.c_str());
    if (!writingfile)
        return (err_msg("you cannot write in the file"));

    std::stringstream strfile;
    strfile << readingfile.rdbuf();
    if(readingfile.bad())
        return (err_msg("reading file failed."));
    std::string fullfile = strfile.str();

    std::string res;
    size_t pos = 0, findpos = 0;
    findpos = fullfile.find(s1, pos);
    while (findpos != std::string::npos)
    {
        res += fullfile.substr(pos, findpos - pos) + s2;
        pos = findpos + lens1;
        findpos = fullfile.find(s1, pos);
    }
    res = res + fullfile.substr(pos);
    writingfile << res;
    writingfile.close();
    if (!writingfile)
        return (err_msg("writing to the file failed"));

    return (0);
}

/*int main(int argc, char **argv)
{
    if (argc != 4)
        return (err_msg("the input must be ./Sed_is_for_losers filename s1 s2"));

    std::string filename = argv[1];
    std::string s1 = argv[2];
    std::string s2 = argv[3];

    size_t lens1 = s1.length();
    if (!lens1)
        return (err_msg("s1 is empty"));

    std::ifstream readingfile(filename.c_str());
    if (!readingfile)
        return (err_msg("you cannot read from the file"));
    readingfile.peek();
    if(readingfile.bad() || (readingfile.fail() && !readingfile.eof()))
        return (err_msg("reading file failed."));
    readingfile.clear();

    std::string replacefilename = filename + ".replace";
    std::ofstream writingfile(replacefilename.c_str());
    if (!writingfile)
        return (err_msg("you cannot write in the file"));

    std::string line, repline;
    size_t pos = 0, findpos = 0;
    while (getline(readingfile, line))
    {
        pos = 0;
        findpos = line.find(s1, pos);
        while (findpos != std::string::npos)
        {
            repline += line.substr(pos, findpos - pos) + s2;
            pos = findpos + lens1;
            findpos = line.find(s1, pos);
        }
        repline = repline + line.substr(pos);
        writingfile << repline;
        if (!readingfile.eof())
            writingfile << "\n";
        repline.clear();
    }

    return (0);
}*/