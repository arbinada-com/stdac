#include <string>
#include <iostream>
#include <sstream>
#include "stdac.h"

std::string show_usage()
{
    std::stringstream ss;
    ss << "Usage:"
        << "\n\t" << "connect <connection string>";
    return ss.str();
}

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        std::cerr << "Connection string not specified" << std::endl;
        std::cout << show_usage() << std::endl;
        return 1;
    }
    std::string cs(argv[1]);
    stdac::connection cn(cs);
    cn.open();
    cn.close();
    return 0;
}