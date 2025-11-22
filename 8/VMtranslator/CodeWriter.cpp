#include "CodeWriter.h"
#include <sstream>
#include <stdexcept>

CodeWriter::CodeWriter(const std::string &outputPath)
    : labelID(0), returnID(0) {
    outFile.open(outputPath);
    if (!outFile)
        throw std::runtime_error("Unable to open output file: " + outputPath);
}

CodeWriter::~CodeWriter() {
    if (outFile.is_open())
        outFile.close();
}

void CodeWriter::setFileName(const std::string &file) {
    currentFile = file;
}

void CodeWriter::emit(const std::string &line) {
    outFile << line << '\n';
}

std::string CodeWriter::makeLabel(const std::string &base) {
    std::ostringstream oss;
    oss << base << "_" << labelID++;
    return oss.str();
}

void CodeWriter::writeInit() {
    emit("// bootstrap code");
    emit("@256");
    emit("D=A");
    emit("@SP");
    emit("M=D");
    writeCall("Sys.init", 0);
}

void CodeWriter::writeArithmetic(const std::string &cmd) {
    emit("// arithmetic " + cmd);

    if (cmd == "neg" || cmd == "not") {
        emit("@SP");
        emit("A=M-1");
        emit(cmd == "neg" ? "M=-M" : "M=!M");
        return;
    }

    emit("@SP");
    emit("AM=M-1");
    emit("D=M");
    emit("A=A-1");

    if (cmd == "add") emit("M=M+D");
    else if (cmd == "sub") emit("M=M-D");
    else if (cmd == "and") emit("M=M&D");
    else if (cmd == "or")  emit("M=M|D");
    else if (cmd == "eq" || cmd == "lt" || cmd == "gt") {
        std::string t = makeLabel("TRUE"), e = makeLabel("END");
        emit("D=M-D");
        emit("@" + t);
        emit(cmd == "eq" ? "D;JEQ" : (cmd == "lt" ? "D;JLT" : "D;JGT"));
        emit("@SP"); emit("A=M-1"); emit("M=0");
        emit("@" + e); emit("0;JMP");
        emit("(" + t + ")");
        emit("@SP"); emit("A=M-1"); emit("M=-1");
        emit("(" + e + ")");
    }
}

void CodeWriter::writePushPop(const std::string &type, const std::string &seg, int idx) {
    emit("// " + type + " " + seg + " " + std::to_string(idx));

    auto pushD = [&]() {
        emit("@SP"); emit("A=M"); emit("M=D");
        emit("@SP"); emit("M=M+1");
    };

    auto popTo = [&](const std::string &dest) {
        emit("@SP"); emit("AM=M-1"); emit("D=M");
        emit("@" + dest); emit("M=D");
    };

    if (type == "push") {
        if (seg == "constant") {
            emit("@" + std::to_string(idx));
            emit("D=A"); pushD();
        } else if (seg == "temp") {
            emit("@" + std::to_string(5 + idx));
            emit("D=M"); pushD();
        } else if (seg == "pointer") {
            emit(idx == 0 ? "@THIS" : "@THAT");
            emit("D=M"); pushD();
        } else if (seg == "static") {
            emit("@" + currentFile + "." + std::to_string(idx));
            emit("D=M"); pushD();
        } else {
            std::string base =
                (seg == "local") ? "LCL" :
                (seg == "argument") ? "ARG" :
                (seg == "this") ? "THIS" : "THAT";
            emit("@" + base);
            emit("D=M");
            emit("@" + std::to_string(idx));
            emit("A=D+A");
            emit("D=M"); pushD();
        }
    } else if (type == "pop") {
        if (seg == "temp") {
            popTo(std::to_string(5 + idx));
        } else if (seg == "pointer") {
            popTo(idx == 0 ? "THIS" : "THAT");
        } else if (seg == "static") {
            popTo(currentFile + "." + std::to_string(idx));
        } else {
            std::string base =
                (seg == "local") ? "LCL" :
                (seg == "argument") ? "ARG" :
                (seg == "this") ? "THIS" : "THAT";
            emit("@" + base); emit("D=M");
            emit("@" + std::to_string(idx)); emit("D=D+A");
            emit("@R13"); emit("M=D");
            emit("@SP"); emit("AM=M-1"); emit("D=M");
            emit("@R13"); emit("A=M"); emit("M=D");
        }
    }
}

void CodeWriter::writeLabel(const std::string &label) {
    emit("// label " + label);
    emit("(" + label + ")");
}

void CodeWriter::writeGoto(const std::string &label) {
    emit("// goto " + label);
    emit("@" + label);
    emit("0;JMP");
}

void CodeWriter::writeIf(const std::string &label) {
    emit("// if-goto " + label);
    emit("@SP"); emit("AM=M-1"); emit("D=M");
    emit("@" + label); emit("D;JNE");
}

void CodeWriter::writeFunction(const std::string &name, int nVars) {
    emit("// function " + name + " " + std::to_string(nVars));
    emit("(" + name + ")");
    for (int i = 0; i < nVars; ++i) {
        emit("@0"); emit("D=A");
        emit("@SP"); emit("A=M"); emit("M=D");
        emit("@SP"); emit("M=M+1");
    }
}

void CodeWriter::writeCall(const std::string &name, int nArgs) {
    emit("// call " + name + " " + std::to_string(nArgs));
    std::string ret = name + "$ret." + std::to_string(returnID++);
    emit("@" + ret); emit("D=A");
    emit("@SP"); emit("A=M"); emit("M=D"); emit("@SP"); emit("M=M+1");

    for (std::string seg : {"LCL", "ARG", "THIS", "THAT"}) {
        emit("@" + seg); emit("D=M"); emit("@SP"); emit("A=M"); emit("M=D");
        emit("@SP"); emit("M=M+1");
    }

    emit("@SP"); emit("D=M");
    emit("@" + std::to_string(nArgs + 5)); emit("D=D-A");
    emit("@ARG"); emit("M=D");
    emit("@SP"); emit("D=M"); emit("@LCL"); emit("M=D");
    emit("@" + name); emit("0;JMP");
    emit("(" + ret + ")");
}

void CodeWriter::writeReturn() {
    emit("// return");
    emit("@LCL"); emit("D=M"); emit("@R13"); emit("M=D");
    emit("@5"); emit("A=D-A"); emit("D=M"); emit("@R14"); emit("M=D");

    emit("@SP"); emit("AM=M-1"); emit("D=M");
    emit("@ARG"); emit("A=M"); emit("M=D");
    emit("@ARG"); emit("D=M+1"); emit("@SP"); emit("M=D");

    for (std::string seg : {"THAT", "THIS", "ARG", "LCL"}) {
        emit("@R13"); emit("AM=M-1"); emit("D=M");
        emit("@" + seg); emit("M=D");
    }

    emit("@R14"); emit("A=M"); emit("0;JMP");
}
