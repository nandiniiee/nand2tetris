// VMWriter.cpp
#include "VMWriter.h"

VMWriter::VMWriter(const string& path) {
    out.open(path);
}

void VMWriter::writePush(const string& segment, int index) {
    out << "push " << segment << " " << index << "\n";
}
void VMWriter::writePop(const string& segment, int index) {
    out << "pop " << segment << " " << index << "\n";
}
void VMWriter::writeArithmetic(const string& command) {
    out << command << "\n";
}
void VMWriter::writeLabel(const string& label) {
    out << "label " << label << "\n";
}
void VMWriter::writeGoto(const string& label) {
    out << "goto " << label << "\n";
}
void VMWriter::writeIf(const string& label) {
    out << "if-goto " << label << "\n";
}
void VMWriter::writeCall(const string& name, int nArgs) {
    out << "call " << name << " " << nArgs << "\n";
}
void VMWriter::writeFunction(const string& name, int nLocals) {
    out << "function " << name << " " << nLocals << "\n";
}
void VMWriter::writeReturn() {
    out << "return\n";
}
void VMWriter::close() {
    out.close();
}
