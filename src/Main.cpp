#include "employee.h"

#include <windows.h>

#include <conio.h>   
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

static void print_win_error(const char* msg)
{
    std::cout << msg << "\n";
    std::cout << "GetLastError = " << GetLastError() << "\n";
}

static std::string get_exe_dir()
{
    char path[MAX_PATH]{};
    GetModuleFileNameA(NULL, path, MAX_PATH);
    std::string full(path);

    const std::size_t pos = full.find_last_of("\\/");
    if (pos == std::string::npos)
        return ".";

    return full.substr(0, pos);
}

static bool run_process_and_wait(const std::string& commandLine, HANDLE& outProcessHandle)
{
    STARTUPINFOA si;
    PROCESS_INFORMATION pi;

    ZeroMemory(&si, sizeof(si));
    si.cb = sizeof(si);
    ZeroMemory(&pi, sizeof(pi));


    std::vector<char> cmd(commandLine.begin(), commandLine.end());
    cmd.push_back('\0');

    if (!CreateProcessA(
        NULL,               // lpApplicationName
        cmd.data(),         // lpCommandLine
        NULL,               // lpProcessAttributes
        NULL,               // lpThreadAttributes
        FALSE,              // bInheritHandles
        CREATE_NEW_CONSOLE, // dwCreationFlags
        NULL,               // lpEnvironment
        NULL,               // lpCurrentDirectory
        &si,                // lpStartupInfo
        &pi))               // lpProcessInformation
    {
        print_win_error("CreateProcess failed.");
        return false;
    }

    outProcessHandle = pi.hProcess;

    WaitForSingleObject(pi.hProcess, INFINITE);

    CloseHandle(pi.hThread);
    return true;
}

static void print_binary_file(const char* fileName)
{
    std::ifstream in(fileName, std::ios::binary);
    if (!in)
    {
        std::cout << "Cannot open binary file for reading: " << fileName << "\n";
        return;
    }

    std::cout << "\n--- Binary file contents ---\n";
    std::cout << "Num\tName\tHours\n";

    employee e{};
    while (in.read(reinterpret_cast<char*>(&e), sizeof(employee)))
    {
        std::cout << e.num << "\t" << e.name << "\t" << e.hours << "\n";
    }
    std::cout << "----------------------------\n\n";
}

static void print_text_file(const char* fileName)
{
    std::ifstream in(fileName);
    if (!in)
    {
        std::cout << "Cannot open report file for reading: " << fileName << "\n";
        return;
    }

    std::cout << "\n--- Report ---\n";
    std::string line;
    while (std::getline(in, line))
    {
        std::cout << line << "\n";
    }
    std::cout << "--------------\n\n";
}

int main()
{
    std::string binFileName;
    int recordsCount = 0;

    std::cout << "Input binary file name: ";
    std::cin >> binFileName;

    std::cout << "Input records count: ";
    std::cin >> recordsCount;

    if (!std::cin || recordsCount <= 0)
    {
        std::cout << "Invalid records count.\n";
        return 1;
    }

    const std::string exeDir = get_exe_dir();
    const std::string creatorPath = exeDir + "\\Creator.exe";
    const std::string reporterPath = exeDir + "\\Reporter.exe";

    //  Запуск Creator
    std::string creatorCmd =
        "\"" + creatorPath + "\" " +
        "\"" + binFileName + "\" " +
        std::to_string(recordsCount);

    std::cout << "\nStarting Creator...\n";
    HANDLE hCreator = NULL;
    if (!run_process_and_wait(creatorCmd, hCreator))
    {
        std::cout << "Creator was not started.\n";
        return 1;
    }

    DWORD creatorExitCode = 0;
    if (!GetExitCodeProcess(hCreator, &creatorExitCode))
    {
        print_win_error("GetExitCodeProcess failed (Creator).");
        CloseHandle(hCreator);
        return 1;
    }
    CloseHandle(hCreator);

    if (creatorExitCode != 0)
    {
        if (creatorExitCode == 2)
        {
            std::cout << "Cannot create binary file: file already exists.\n";
        }
        else
        {
            std::cout << "Creator failed with error code: "
                << creatorExitCode << "\n";
        }
        return 1;
    }


    // Вывод бинарного файла
    print_binary_file(binFileName.c_str());

    // Запрашиваем параметры для отчёта
    std::string reportFileName;
    double payPerHour = 0.0;

    std::cout << "Input report file name: ";
    std::cin >> reportFileName;

    std::cout << "Input pay per hour: ";
    std::cin >> payPerHour;

    if (!std::cin || payPerHour < 0.0)
    {
        std::cout << "Invalid pay per hour.\n";
        return 1;
    }

    // Запуск Reporter
    std::string reporterCmd =
        "\"" + reporterPath + "\" " +
        "\"" + binFileName + "\" " +
        "\"" + reportFileName + "\" " +
        std::to_string(payPerHour);

    std::cout << "\nStarting Reporter...\n";
    HANDLE hReporter = NULL;
    if (!run_process_and_wait(reporterCmd, hReporter))
    {
        std::cout << "Reporter was not started.\n";
        return 1;
    }

    DWORD reporterExitCode = 0;
    if (!GetExitCodeProcess(hReporter, &reporterExitCode))
    {
        print_win_error("GetExitCodeProcess failed (Reporter).");
        CloseHandle(hReporter);
        return 1;
    }
    CloseHandle(hReporter);

    if (reporterExitCode != 0)
    {
        std::cout << "Reporter finished with error. ExitCode = " << reporterExitCode << "\n";
        return 1;
    }

    // Вывод отчёта
    print_text_file(reportFileName.c_str());

    std::cout << "Done. Press any key to exit.\n";
    _getch();
    return 0;
}
