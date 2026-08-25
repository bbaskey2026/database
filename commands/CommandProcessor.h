#ifndef COMMAND_PROCESSOR_H
#define COMMAND_PROCESSOR_H

#include "../db/Database.h"
#include <string>
#include <vector>

class CommandProcessor {
private:
    Database& db;

    std::vector<std::string> tokenize(const std::string& input) const;
    void printHelp() const;

public:
    explicit CommandProcessor(Database& db);
    bool execute(const std::string& inputLine);
};

#endif // COMMAND_PROCESSOR_H
