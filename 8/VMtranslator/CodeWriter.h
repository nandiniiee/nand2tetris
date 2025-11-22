#ifndef CODEWRITER_H
#define CODEWRITER_H

#include <string>
#include <fstream>

class CodeWriter {
public:
    explicit CodeWriter(const std::string &outputPath);
    ~CodeWriter();

    void setFileName(const std::string &file);
    void writeInit();
    void writeArithmetic(const std::string &cmd);
    void writePushPop(const std::string &type, const std::string &segment, int index);
    void writeLabel(const std::string &label);
    void writeGoto(const std::string &label);
    void writeIf(const std::string &label);
    void writeFunction(const std::string &name, int nVars);
    void writeCall(const std::string &name, int nArgs);
    void writeReturn();

private:
    std::ofstream outFile;
    std::string currentFile;
    int labelID;
    int returnID;

    std::string makeLabel(const std::string &base);
    void emit(const std::string &line);
};

#endif
