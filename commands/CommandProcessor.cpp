#include "CommandProcessor.h"
#include <iostream>
#include <cctype>
#include <iomanip>
#include <algorithm>

// ANSI color codes (ASCII-safe, no Unicode)
namespace UI {
    const char* RESET     = "\033[0m";
    const char* BOLD      = "\033[1m";
    const char* DIM       = "\033[2m";
    const char* CYAN      = "\033[36m";
    const char* GREEN     = "\033[32m";
    const char* YELLOW    = "\033[33m";
    const char* RED       = "\033[31m";
    const char* MAGENTA   = "\033[35m";
    const char* BLUE      = "\033[34m";
    const char* WHITE     = "\033[97m";
    const char* BCYAN     = "\033[1;36m";
    const char* BGREEN    = "\033[1;32m";
    const char* BYELLOW   = "\033[1;33m";
    const char* BRED      = "\033[1;31m";
    const char* BMAGENTA  = "\033[1;35m";
    const char* BBLUE     = "\033[1;34m";
    const char* BWHITE    = "\033[1;97m";
    const char* GRAY      = "\033[90m";
}

CommandProcessor::CommandProcessor(Database& db) : db(db) {}

std::vector<std::string> CommandProcessor::tokenize(const std::string& input) const {
    std::vector<std::string> tokens;
    std::string current;
    bool inQuotes = false;

    for (size_t i = 0; i < input.length(); ++i) {
        char c = input[i];

        if (c == '"') {
            inQuotes = !inQuotes;
        } else if (std::isspace(static_cast<unsigned char>(c)) && !inQuotes) {
            if (!current.empty()) {
                tokens.push_back(current);
                current.clear();
            }
        } else {
            current.push_back(c);
        }
    }

    if (!current.empty()) {
        tokens.push_back(current);
    }

    return tokens;
}

// Helper: print a formatted key-value table with ASCII box drawing
static void printKVTable(const std::unordered_map<std::string, std::string>& data, const std::string& title) {
    if (data.empty()) {
        std::cout << UI::GRAY << "    +-------------------------------+" << "\n"
                  << "    |  " << UI::DIM << "(empty table)" << UI::GRAY << "                |" << "\n"
                  << "    +-------------------------------+" << UI::RESET << "\n";
        return;
    }

    // Calculate column widths
    size_t maxKey = 3, maxVal = 5;
    for (const auto& pair : data) {
        maxKey = std::max(maxKey, pair.first.length());
        maxVal = std::max(maxVal, pair.second.length());
    }
    maxKey = std::min(maxKey, (size_t)25);
    maxVal = std::min(maxVal, (size_t)35);

    // Title
    if (!title.empty()) {
        std::cout << UI::BCYAN << "    " << title << UI::RESET << "\n";
    }

    // Top border
    std::cout << UI::GRAY << "    +" << std::string(maxKey + 2, '-') << "+" << std::string(maxVal + 2, '-') << "+" << UI::RESET << "\n";

    // Header
    std::cout << UI::GRAY << "    | " << UI::BWHITE << std::left << std::setw(maxKey) << "Key" 
              << UI::GRAY << " | " << UI::BWHITE << std::left << std::setw(maxVal) << "Value" 
              << UI::GRAY << " |" << UI::RESET << "\n";

    // Separator
    std::cout << UI::GRAY << "    +" << std::string(maxKey + 2, '-') << "+" << std::string(maxVal + 2, '-') << "+" << UI::RESET << "\n";

    // Data rows
    for (const auto& pair : data) {
        std::string key = pair.first.substr(0, maxKey);
        std::string val = pair.second.substr(0, maxVal);
        std::cout << UI::GRAY << "    | " << UI::CYAN << std::left << std::setw(maxKey) << key 
                  << UI::GRAY << " | " << UI::WHITE << std::left << std::setw(maxVal) << val 
                  << UI::GRAY << " |" << UI::RESET << "\n";
    }

    // Bottom border
    std::cout << UI::GRAY << "    +" << std::string(maxKey + 2, '-') << "+" << std::string(maxVal + 2, '-') << "+" << UI::RESET << "\n";

    // Row count
    std::cout << UI::GRAY << "    " << data.size() << " row(s)" << UI::RESET << "\n";
}

bool CommandProcessor::execute(const std::string& inputLine) {
    std::vector<std::string> tokens = tokenize(inputLine);

    if (tokens.empty()) {
        return true;
    }

    std::string operation = tokens[0];

    // ── CREATE ──
    if (operation == "create") {
        if (tokens.size() < 2) {
            std::cout << UI::BYELLOW << "  [!] " << UI::YELLOW << "Usage: " << UI::BWHITE << "create <table_name>" << UI::RESET << "\n";
            return true;
        }
        std::string tableName = tokens[1];
        if (db.createTable(tableName)) {
            std::cout << UI::BGREEN << "  [OK] " << UI::GREEN << "Table " << UI::BWHITE << "'" << tableName << "'" 
                      << UI::GREEN << " created successfully." << UI::RESET << "\n";
        } else {
            std::cout << UI::BRED << "  [X] " << UI::RED << "Failed to create table. It may already exist or contain invalid characters." << UI::RESET << "\n";
        }
    }

    // ── USE ──
    else if (operation == "use") {
        if (tokens.size() < 2) {
            std::cout << UI::BYELLOW << "  [!] " << UI::YELLOW << "Usage: " << UI::BWHITE << "use <table_name>" << UI::RESET << "\n";
            return true;
        }
        std::string tableName = tokens[1];
        if (db.switchTable(tableName)) {
            std::cout << UI::BGREEN << "  [OK] " << UI::GREEN << "Switched to table " << UI::BWHITE << "'" << tableName << "'" << UI::RESET << "\n";
        } else {
            std::cout << UI::BRED << "  [X] " << UI::RED << "Table " << UI::BWHITE << "'" << tableName << "'" 
                      << UI::RED << " does not exist." << UI::RESET << "\n";
        }
    }

    // ── TABLES ──
    else if (operation == "tables" || 
             (operation == "show" && tokens.size() > 1 && tokens[1] == "tables") ||
             (operation == "list" && tokens.size() > 1 && tokens[1] == "tables")) {
        std::vector<std::string> allTables = db.getTables();
        std::string active = db.getActiveTable();

        std::cout << "\n" << UI::BCYAN << "    +==================================+" << UI::RESET << "\n"
                  << UI::BCYAN << "    |           " << UI::BWHITE << "Tables" << UI::BCYAN << "                   |" << UI::RESET << "\n"
                  << UI::BCYAN << "    +==================================+" << UI::RESET << "\n";
        for (const auto& t : allTables) {
            if (t == active) {
                std::cout << UI::CYAN << "    |  " << UI::BGREEN << " * " << UI::BWHITE << t 
                          << UI::GRAY << " (active)" 
                          << std::string(std::max((int)(24 - t.length() - 9), 1), ' ')
                          << UI::CYAN << "|" << UI::RESET << "\n";
            } else {
                std::cout << UI::CYAN << "    |  " << UI::GRAY << " - " << UI::WHITE << t 
                          << std::string(std::max((int)(24 - t.length()), 1), ' ')
                          << UI::CYAN << "|" << UI::RESET << "\n";
            }
        }
        std::cout << UI::BCYAN << "    +==================================+" << UI::RESET << "\n\n";
    }

    // ── ADD ──
    else if (operation == "add") {
        if (tokens.size() < 3) {
            std::cout << UI::BYELLOW << "  [!] " << UI::YELLOW << "Usage: " << UI::BWHITE << "add <key> <value>" << UI::RESET << "\n"
                      << UI::GRAY  << "       Tip: Use double quotes for spaces -> " 
                      << UI::DIM   << "add name \"John Doe\"" << UI::RESET << "\n";
            return true;
        }
        std::string key = tokens[1];
        std::string value = tokens[2];
        db.put(key, value);
        std::cout << UI::BGREEN << "  [OK] " << UI::GREEN << "Saved " 
                  << UI::BCYAN << key << UI::GREEN << " -> " << UI::BWHITE << value << UI::RESET << "\n";
    }

    // ── GET ──
    else if (operation == "get") {
        if (tokens.size() < 2) {
            std::cout << UI::BYELLOW << "  [!] " << UI::YELLOW << "Usage: " << UI::BWHITE << "get <key>" << UI::RESET << "\n";
            return true;
        }
        std::string key = tokens[1];
        std::string value;
        if (db.get(key, value)) {
            std::cout << UI::BBLUE << "  [>] " << UI::CYAN << key << UI::GRAY << " -> " << UI::BWHITE << value << UI::RESET << "\n";
        } else {
            std::cout << UI::BYELLOW << "  [!] " << UI::YELLOW << "Key " << UI::BWHITE << "'" << key << "'" 
                      << UI::YELLOW << " not found." << UI::RESET << "\n";
        }
    }

    // ── ALL / SHOW / LIST ──
    else if (operation == "all" || operation == "show" || operation == "list") {
        if (tokens.size() > 1) {
            std::string tableName = tokens[1];
            std::unordered_map<std::string, std::string> tableData;
            if (db.getTableData(tableName, tableData)) {
                std::cout << "\n";
                printKVTable(tableData, "[*] Table: " + tableName);
                std::cout << "\n";
            } else {
                std::cout << UI::BRED << "  [X] " << UI::RED << "Table " << UI::BWHITE << "'" << tableName << "'" 
                          << UI::RED << " does not exist." << UI::RESET << "\n";
            }
            return true;
        }

        if (operation == "all") {
            const auto& allData = db.getAll();
            std::string active = db.getActiveTable();
            std::cout << "\n";
            printKVTable(allData, "[*] Table: " + active);
            std::cout << "\n";
        } else {
            std::cout << UI::BYELLOW << "  [!] " << UI::YELLOW << "Usage: " << UI::BWHITE 
                      << operation << " <table_name>" << UI::YELLOW << "  or  " 
                      << UI::BWHITE << operation << " tables" << UI::RESET << "\n";
        }
    }

    // ── DELETE ──
    else if (operation == "delete") {
        if (tokens.size() < 2) {
            std::cout << UI::BYELLOW << "  [!] " << UI::YELLOW << "Usage: " << UI::BWHITE << "delete <key>" << UI::RESET << "\n";
            return true;
        }
        std::string key = tokens[1];
        if (db.remove(key)) {
            std::cout << UI::BGREEN << "  [OK] " << UI::GREEN << "Deleted key " << UI::BWHITE << "'" << key << "'" << UI::RESET << "\n";
        } else {
            std::cout << UI::BYELLOW << "  [!] " << UI::YELLOW << "Key " << UI::BWHITE << "'" << key << "'" 
                      << UI::YELLOW << " not found." << UI::RESET << "\n";
        }
    }

    // ── HELP ──
    else if (operation == "help") {
        printHelp();
    }

    // ── CLEAR ──
    else if (operation == "clear" || operation == "cls") {
        #ifdef _WIN32
            system("cls");
        #else
            system("clear");
        #endif
    }

    // ── EXIT ──
    else if (operation == "exit" || operation == "quit") {
        std::cout << "\n" << UI::BMAGENTA << "  [*] " << UI::MAGENTA << "Thanks for using " 
                  << UI::BCYAN << "MiniDB" << UI::MAGENTA << ". Goodbye!" << UI::RESET << "\n\n";
        return false;
    }

    // ── UNKNOWN ──
    else {
        std::cout << UI::BRED << "  [X] " << UI::RED << "Unknown command: " << UI::BWHITE << "'" << operation << "'" << UI::RESET << "\n"
                  << UI::GRAY << "       Type " << UI::BYELLOW << "help" << UI::GRAY << " for a list of commands." << UI::RESET << "\n";
    }

    return true;
}

void CommandProcessor::printHelp() const {
    std::cout << "\n"
              << UI::BCYAN << "    +===============================================================+" << UI::RESET << "\n"
              << UI::BCYAN << "    |                " << UI::BWHITE << "MiniDB Command Reference" << UI::BCYAN << "                       |" << UI::RESET << "\n"
              << UI::BCYAN << "    +===============================================================+" << UI::RESET << "\n"
              << UI::CYAN  << "    |                                                               |" << UI::RESET << "\n"
              << UI::CYAN  << "    |  " << UI::BYELLOW << "Table Management" << UI::CYAN << "                                                |" << UI::RESET << "\n"
              << UI::CYAN  << "    |    " << UI::BWHITE << "create" << UI::WHITE << " <name>         " << UI::GRAY << "Create a new table" << UI::CYAN << "                  |" << UI::RESET << "\n"
              << UI::CYAN  << "    |    " << UI::BWHITE << "use" << UI::WHITE << " <name>            " << UI::GRAY << "Switch active table" << UI::CYAN << "                 |" << UI::RESET << "\n"
              << UI::CYAN  << "    |    " << UI::BWHITE << "tables" << UI::WHITE << "                " << UI::GRAY << "List all tables" << UI::CYAN << "                     |" << UI::RESET << "\n"
              << UI::CYAN  << "    |    " << UI::BWHITE << "show" << UI::WHITE << " <name>           " << UI::GRAY << "View data in a specific table" << UI::CYAN << "        |" << UI::RESET << "\n"
              << UI::CYAN  << "    |                                                               |" << UI::RESET << "\n"
              << UI::CYAN  << "    |  " << UI::BGREEN << "Data Operations" << UI::CYAN << "                                                 |" << UI::RESET << "\n"
              << UI::CYAN  << "    |    " << UI::BWHITE << "add" << UI::WHITE << " <key> <value>     " << UI::GRAY << "Insert or update a record" << UI::CYAN << "            |" << UI::RESET << "\n"
              << UI::CYAN  << "    |    " << UI::BWHITE << "get" << UI::WHITE << " <key>             " << UI::GRAY << "Retrieve a value by key" << UI::CYAN << "              |" << UI::RESET << "\n"
              << UI::CYAN  << "    |    " << UI::BWHITE << "all" << UI::WHITE << "                   " << UI::GRAY << "Show all records in active table" << UI::CYAN << "      |" << UI::RESET << "\n"
              << UI::CYAN  << "    |    " << UI::BWHITE << "delete" << UI::WHITE << " <key>          " << UI::GRAY << "Remove a record by key" << UI::CYAN << "               |" << UI::RESET << "\n"
              << UI::CYAN  << "    |                                                               |" << UI::RESET << "\n"
              << UI::CYAN  << "    |  " << UI::BMAGENTA << "General" << UI::CYAN << "                                                         |" << UI::RESET << "\n"
              << UI::CYAN  << "    |    " << UI::BWHITE << "help" << UI::WHITE << "                  " << UI::GRAY << "Show this reference" << UI::CYAN << "                  |" << UI::RESET << "\n"
              << UI::CYAN  << "    |    " << UI::BWHITE << "clear" << UI::WHITE << "                 " << UI::GRAY << "Clear the screen" << UI::CYAN << "                     |" << UI::RESET << "\n"
              << UI::CYAN  << "    |    " << UI::BWHITE << "exit" << UI::WHITE << "                  " << UI::GRAY << "Quit MiniDB" << UI::CYAN << "                          |" << UI::RESET << "\n"
              << UI::CYAN  << "    |                                                               |" << UI::RESET << "\n"
              << UI::CYAN  << "    |  " << UI::GRAY << "Tip: Use quotes for values with spaces -> " << UI::DIM << "add name \"John\"" << UI::CYAN << "    |" << UI::RESET << "\n"
              << UI::BCYAN << "    +===============================================================+" << UI::RESET << "\n\n";
}
