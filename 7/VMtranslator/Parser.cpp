#include "Parser.h"
#include <fstream>
#include <sstream>
#include <stdexcept>

// initialize static container
std::unordered_set<std::string> Parser::arithmeticCmds;

void Parser::loadArithmetic() {
    arithmeticCmds = {
        "add","sub","neg",
        "eq","gt","lt",
        "and","or","not"
    };
}

Parser::Parser(const std::string &filename) : currIndex(0) {
    if (arithmeticCmds.empty()) {
        loadArithmetic();
    }

    std::ifstream input(filename);
    if (!input) {
        throw std::runtime_error("Unable to open file: " + filename);
    }

    std::string line;
    while (std::getline(input, line)) {
        auto commentPos = line.find("//");
        if (commentPos != std::string::npos) {
            line = line.substr(0, commentPos);
        }

        // trim
        auto begin = line.find_first_not_of(" \t\r\n");
        auto finish = line.find_last_not_of(" \t\r\n");

        if (begin != std::string::npos && finish != std::string::npos) {
            lines.push_back(line.substr(begin, finish - begin + 1));
        }
    }
}

bool Parser::hasMoreCommands() const {
    return currIndex < lines.size();
}

void Parser::advance() {
    if (!hasMoreCommands()) {
        throw std::runtime_error("advance() called with no remaining commands");
    }

    current = lines[currIndex++];
    std::istringstream iss(current);
    std::vector<std::string> tokens;
    std::string part;

    while (iss >> part) {
        tokens.push_back(part);
    }

    if (tokens.empty()) {
        throw std::runtime_error("Empty command encountered");
    }

    // determine command type
    if (arithmeticCmds.count(tokens[0])) {
        currType = C_ARITHMETIC;
        firstArg = tokens[0];
    } else if (tokens[0] == "return") {
        currType = C_RETURN;
        firstArg = "return";
    } else {
        if (tokens[0] == "push") currType = C_PUSH;
        else if (tokens[0] == "pop") currType = C_POP;
        else if (tokens[0] == "label") currType = C_LABEL;
        else if (tokens[0] == "goto") currType = C_GOTO;
        else if (tokens[0] == "if-goto") currType = C_IF;
        else if (tokens[0] == "function") currType = C_FUNCTION;
        else if (tokens[0] == "call") currType = C_CALL;
        else throw std::runtime_error("Invalid command: " + tokens[0]);

        if (tokens.size() < 2) {
            throw std::runtime_error("Missing arguments for command: " + tokens[0]);
        }
        firstArg = tokens[1];

        if (currType == C_PUSH || currType == C_POP || currType == C_FUNCTION || currType == C_CALL) {
            if (tokens.size() < 3) {
                throw std::runtime_error("Missing numeric argument for command: " + tokens[0]);
            }
            secondArg = std::stoi(tokens[2]);
        }
    }
}

Parser::CommandType Parser::commandType() const {
    return currType;
}

std::string Parser::arg1() const {
    if (currType == C_RETURN) {
        throw std::runtime_error("arg1() not valid for RETURN command");
    }
    return firstArg;
}

int Parser::arg2() const {
    if (currType == C_PUSH || currType == C_POP || currType == C_FUNCTION || currType == C_CALL) {
        return secondArg;
    }
    throw std::runtime_error("arg2() not valid for this command type");
}
