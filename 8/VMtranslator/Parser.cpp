#include "Parser.h"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <cctype>
#include <stdexcept>

Parser::Parser(const std::string &filePath) : pos(0) {
    std::ifstream fin(filePath);
    if (!fin) throw std::runtime_error("Cannot open: " + filePath);

    std::string line;
    while (std::getline(fin, line)) {
        auto comment = line.find("//");
        if (comment != std::string::npos) line.erase(comment);
        clean(line);
        if (!line.empty()) cmds.push_back(line);
    }
}

void Parser::clean(std::string &s) const {
    s.erase(s.begin(), std::find_if(s.begin(), s.end(),
        [](unsigned char ch) { return !std::isspace(ch); }));
    s.erase(std::find_if(s.rbegin(), s.rend(),
        [](unsigned char ch) { return !std::isspace(ch); }).base(), s.end());
}

bool Parser::hasMoreCommands() const { return pos < cmds.size(); }

void Parser::advance() { if (hasMoreCommands()) ++pos; }

CommandType Parser::commandType() const {
    if (!hasMoreCommands()) return CommandType::C_UNKNOWN;
    std::istringstream iss(cmds[pos]);
    std::string cmd; iss >> cmd;

    if (cmd == "push") return CommandType::C_PUSH;
    if (cmd == "pop") return CommandType::C_POP;
    if (cmd == "label") return CommandType::C_LABEL;
    if (cmd == "goto") return CommandType::C_GOTO;
    if (cmd == "if-goto") return CommandType::C_IF;
    if (cmd == "function") return CommandType::C_FUNCTION;
    if (cmd == "call") return CommandType::C_CALL;
    if (cmd == "return") return CommandType::C_RETURN;

    static const std::vector<std::string> ops =
        {"add","sub","neg","eq","gt","lt","and","or","not"};
    if (std::find(ops.begin(), ops.end(), cmd) != ops.end())
        return CommandType::C_ARITHMETIC;

    return CommandType::C_UNKNOWN;
}

std::string Parser::arg1() const {
    if (!hasMoreCommands()) return "";
    std::istringstream iss(cmds[pos]);
    std::string first; iss >> first;
    auto t = commandType();
    if (t == CommandType::C_ARITHMETIC) return first;
    if (t == CommandType::C_RETURN) return "";
    std::string arg; iss >> arg; return arg;
}

int Parser::arg2() const {
    if (!hasMoreCommands()) return -1;
    std::istringstream iss(cmds[pos]);
    std::string first, seg; int val;
    iss >> first;
    if (commandType() == CommandType::C_PUSH ||
        commandType() == CommandType::C_POP ||
        commandType() == CommandType::C_FUNCTION ||
        commandType() == CommandType::C_CALL) {
        iss >> seg >> val;
        return val;
    }
    return -1;
}

void Parser::reset() { pos = 0; }
