#include "employee.h"

#include <cstdlib>  
#include <cstring>  
#include <fstream>
#include <iostream>

static void print_usage()
{
    std::cout << "Usage: Creator <binary_file_name> <records_count>\n";
}

int main(int argc, char* argv[])
{
    if (argc != 3)
    {
        print_usage();
        return 1;
    }

    const char* fileName = argv[1];
    const int n = std::atoi(argv[2]);
    if (n <= 0)
    {
        std::cout << "Error: records_count must be > 0\n";
        return 1;
    }

    
    std::ifstream test(fileName, std::ios::binary);
    if (test)
    {
        std::cout << "Error: file already exists: " << fileName << "\n";
        return 2;  
    }

   
    std::ofstream out(fileName, std::ios::binary);
    if (!out)
    {
        std::cout << "Error: cannot open file for writing\n";
        return 1;
    }


    for (int i = 0; i < n; ++i)
    {
        employee e{};
        std::cout << "\nEmployee #" << (i + 1) << "\n";

        std::cout << "num: ";
        if (!(std::cin >> e.num))
        {
            std::cout << "Input error.\n";
            return 1;
        }

        std::cout << "name (<= 9 chars, no spaces): ";
        char temp[256]{};
        std::cin >> temp;

        std::memset(e.name, 0, sizeof(e.name));
        std::strncpy(e.name, temp, 9);

        std::cout << "hours: ";
        if (!(std::cin >> e.hours))
        {
            std::cout << "Input error.\n";
            return 1;
        }



        out.write(reinterpret_cast<const char*>(&e), sizeof(employee));
        if (!out)
        {
            std::cout << "Write error.\n";
            return 1;
        }
    }

    out.close();
    std::cout << "\nOK: file created: " << fileName << "\n";
    return 0;
}
