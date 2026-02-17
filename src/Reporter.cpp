#include "employee.h"

#include <algorithm>
#include <cstdlib>   // atof
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

static void print_usage()
{
    std::cout << "Usage: Reporter <binary_file_name> <report_file_name> <pay_per_hour>\n"
        << "Example: Reporter employees.bin report.txt 25.5\n";
}

int main(int argc, char* argv[])
{
    if (argc != 4)
    {
        print_usage();
        return 1;
    }

    const char* binFileName = argv[1];
    const char* reportFileName = argv[2];
    const double payPerHour = std::atof(argv[3]);

    if (payPerHour < 0.0)
    {
        std::cout << "Error: pay_per_hour must be >= 0\n";
        return 1;
    }

    std::ifstream in(binFileName, std::ios::binary);
    if (!in)
    {
        std::cout << "Error: cannot open binary file for reading: " << binFileName << "\n";
        return 1;
    }


    std::vector<employee> employees;
    employee e{};

    while (in.read(reinterpret_cast<char*>(&e), sizeof(employee)))
    {
        employees.push_back(e);
    }


    if (employees.empty())
    {
        std::cout << "Warning: binary file has no records.\n";
    }

    // Сортируем по идентификационному номеру
    std::sort(employees.begin(), employees.end(),
        [](const employee& a, const employee& b) { return a.num < b.num; });

    std::ofstream out(reportFileName);
    if (!out)
    {
        std::cout << "Error: cannot open report file for writing: " << reportFileName << "\n";
        return 1;
    }

  
    out << "Report for file \"" << binFileName << "\"\n";
    out << "Number\tName\tHours\tSalary\n";


 
    out << std::fixed << std::setprecision(2);
    for (const auto& emp : employees)
    {
        const double salary = emp.hours * payPerHour;
        out << emp.num << "\t" << emp.name << "\t" << emp.hours << "\t" << salary << "\n";
    }

    out.close();
    in.close();

    std::cout << "OK: report created: " << reportFileName << "\n";
    return 0;
}
