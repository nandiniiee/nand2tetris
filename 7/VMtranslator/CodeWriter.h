#ifndef CODE_WRITER_H
#define CODE_WRITER_H

#include <fstream>
#include <string>
#include "Parser.h"

class CodeWriter {
public:
    explicit CodeWriter(const std::string& outputPath);

    // write arithmetic commands like add, sub, eq, etc.
    void translateArithmetic(const std::string& cmd);

    // write push / pop commands
    void translatePushPop(Parser::CommandType type, const std::string& segment, int idx);

    // close the file when done
    void finish();

private:
    std::ofstream fout;
    int comparisonCount;

    std::string resolveSegmentBase(const std::string& seg);
};

#endif
