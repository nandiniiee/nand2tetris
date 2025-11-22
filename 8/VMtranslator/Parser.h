#ifndef PARSER_H
#define PARSER_H

#include <string>
#include <vector>

enum class CommandType {
    C_ARITHMETIC, C_PUSH, C_POP, C_LABEL, C_GOTO,
    C_IF, C_FUNCTION, C_RETURN, C_CALL, C_UNKNOWN
};

class Parser {
public:
    explicit Parser(const std::string &filePath);
    bool hasMoreCommands() const;
    void advance();
    CommandType commandType() const;
    std::string arg1() const;
    int arg2() const;
    void reset();

private:
    std::vector<std::string> cmds;
    size_t pos;
    void clean(std::string &line) const;
};

#endif
