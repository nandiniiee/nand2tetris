// VMWriter.h
#pragma once
#include <string>
#include <fstream>
using namespace std;

class VMWriter {
private:
    ofstream out;
public:
    VMWriter(const string& path);
    void writePush(const string& segment, int index);
    void writePop(const string& segment, int index);
    void writeArithmetic(const string& command);
    void writeLabel(const string& label);
    void writeGoto(const string& label);
    void writeIf(const string& label);
    void writeCall(const string& name, int nArgs);
    void writeFunction(const string& name, int nLocals);
    void writeReturn();
    void close();
};
