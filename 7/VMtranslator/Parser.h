#ifndef PARSER_H
#define PARSER_H

#include <string>
#include <vector>
#include <unordered_set>

class Parser {
public:
    enum CommandType {
        C_ARITHMETIC,
        C_PUSH,
        C_POP,
        C_LABEL,
        C_GOTO,
        C_IF,
        C_FUNCTION,
        C_RETURN,
        C_CALL
    };

    explicit Parser(const std::string &filename);

    bool hasMoreCommands() const;
    void advance();

    CommandType commandType() const;
    std::string arg1() const;
    int arg2() const;

private:
    // static utility set
    static std::unordered_set<std::string> arithmeticCmds;
    static void loadArithmetic();

    // parsed lines
    std::vector<std::string> lines;
    size_t currIndex;

    // info about current command
    std::string current;
    CommandType currType;
    std::string firstArg;
    int secondArg{};
};

#endif
