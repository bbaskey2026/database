#include "db/Database.h"
#include "commands/CommandProcessor.h"
#include <iostream>
#include <string>

#ifdef _WIN32
#include <windows.h>
#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif
#endif

// Enable ANSI escape codes on Windows
void enableAnsiColors() {
#ifdef _WIN32
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;
    GetConsoleMode(hOut, &dwMode);
    dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
    SetConsoleMode(hOut, dwMode);
#endif
}

// ANSI color codes
namespace Color {
    const char* RESET     = "\033[0m";
    const char* BOLD      = "\033[1m";
    const char* DIM       = "\033[2m";
    const char* CYAN      = "\033[36m";
    const char* GREEN     = "\033[32m";
    const char* YELLOW    = "\033[33m";
    const char* MAGENTA   = "\033[35m";
    const char* BLUE      = "\033[34m";
    const char* WHITE     = "\033[97m";
    const char* BCYAN     = "\033[1;36m";
    const char* BGREEN    = "\033[1;32m";
    const char* BYELLOW   = "\033[1;33m";
    const char* BMAGENTA  = "\033[1;35m";
    const char* BBLUE     = "\033[1;34m";
    const char* BWHITE    = "\033[1;97m";
    const char* GRAY      = "\033[90m";
}

void printBanner() {
    std::cout << "\n";
    std::cout << Color::BCYAN 
              << "    +================================================+" << "\n"
              << "    |                                                |" << "\n"
              << "    |    " << Color::BWHITE << " __  __ _       _ ____  ____  " << Color::BCYAN << "           |" << "\n"
              << "    |    " << Color::BWHITE << "|  \\/  (_)_ __ (_)  _ \\| __ ) " << Color::BCYAN << "          |" << "\n"
              << "    |    " << Color::BWHITE << "| |\\/| | | '_ \\| | | | |  _ \\ " << Color::BCYAN << "         |" << "\n"
              << "    |    " << Color::BWHITE << "| |  | | | | | | | |_| | |_) |" << Color::BCYAN << "         |" << "\n"
              << "    |    " << Color::BWHITE << "|_|  |_|_|_| |_|_|____/|____/ " << Color::BCYAN << "          |" << "\n"
              << "    |                                                |" << "\n"
              << "    +================================================+" << Color::RESET << "\n\n";

    std::cout << Color::GRAY  << "     --- A Lightweight Key-Value Database Engine ---" << Color::RESET << "\n";
    std::cout << Color::GRAY  << "     Version 2.0  |  Type " 
              << Color::BYELLOW << "help" 
              << Color::GRAY  << " for commands" << Color::RESET << "\n\n";
}

int main() {
    enableAnsiColors();

    Database db("minidb.db");
    printBanner();

    CommandProcessor processor(db);
    std::string input;

    while (true) {
        std::cout << Color::BBLUE << "  >> " 
                  << Color::GRAY << "[" 
                  << Color::BGREEN << db.getActiveTable() 
                  << Color::GRAY << "]" 
                  << Color::BWHITE << " ~> " << Color::RESET;

        if (!std::getline(std::cin, input)) {
            std::cout << "\n";
            break;
        }

        if (!processor.execute(input)) {
            break;
        }
    }

    return 0;
}