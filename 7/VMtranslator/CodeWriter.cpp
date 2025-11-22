#include "CodeWriter.h"
#include <stdexcept>
#include <iostream>

CodeWriter::CodeWriter(const std::string& outputPath) : comparisonCount(0) {
    fout.open(outputPath);
    if (!fout.is_open()) {
        throw std::runtime_error("Unable to open output file: " + outputPath);
    }
}

std::string CodeWriter::resolveSegmentBase(const std::string& seg) {
    if (seg == "local") return "LCL";
    if (seg == "argument") return "ARG";
    if (seg == "this") return "THIS";
    if (seg == "that") return "THAT";
    return "";
}

void CodeWriter::translateArithmetic(const std::string& cmd) {
    if (cmd == "add" || cmd == "sub" || cmd == "and" || cmd == "or") {
        fout << "@SP\nAM=M-1\nD=M\nA=A-1\n";
        if (cmd == "add") fout << "M=M+D\n";
        else if (cmd == "sub") fout << "M=M-D\n";
        else if (cmd == "and") fout << "M=M&D\n";
        else fout << "M=M|D\n";
    } else if (cmd == "neg" || cmd == "not") {
        fout << "@SP\nA=M-1\n";
        if (cmd == "neg") fout << "M=-M\n";
        else fout << "M=!M\n";
    } else if (cmd == "eq" || cmd == "gt" || cmd == "lt") {
        std::string trueLabel = "CMP_TRUE" + std::to_string(comparisonCount);
        std::string endLabel  = "CMP_END" + std::to_string(comparisonCount);
        comparisonCount++;

        fout << "@SP\nAM=M-1\nD=M\nA=A-1\nD=M-D\n";
        fout << "@" << trueLabel << "\n";
        if (cmd == "eq") fout << "D;JEQ\n";
        else if (cmd == "gt") fout << "D;JGT\n";
        else fout << "D;JLT\n";

        fout << "@SP\nA=M-1\nM=0\n@" << endLabel << "\n0;JMP\n";
        fout << "(" << trueLabel << ")\n@SP\nA=M-1\nM=-1\n";
        fout << "(" << endLabel << ")\n";
    } else {
        throw std::runtime_error("Invalid arithmetic command: " + cmd);
    }
}

void CodeWriter::translatePushPop(Parser::CommandType type, const std::string& seg, int idx) {
    if (type == Parser::C_PUSH) {
        if (seg == "constant") {
            fout << "@" << idx << "\nD=A\n@SP\nA=M\nM=D\n@SP\nM=M+1\n";
        } else if (seg == "local" || seg == "argument" || seg == "this" || seg == "that") {
            fout << "@" << idx << "\nD=A\n@" << resolveSegmentBase(seg) << "\nA=M+D\nD=M\n";
            fout << "@SP\nA=M\nM=D\n@SP\nM=M+1\n";
        } else if (seg == "temp") {
            fout << "@R" << (5 + idx) << "\nD=M\n@SP\nA=M\nM=D\n@SP\nM=M+1\n";
        } else if (seg == "pointer") {
            fout << (idx == 0 ? "@THIS\nD=M\n" : "@THAT\nD=M\n");
            fout << "@SP\nA=M\nM=D\n@SP\nM=M+1\n";
        } else if (seg == "static") {
            fout << "@R" << (16 + idx) << "\nD=M\n@SP\nA=M\nM=D\n@SP\nM=M+1\n";
        }
    } else if (type == Parser::C_POP) {
        if (seg == "local" || seg == "argument" || seg == "this" || seg == "that") {
            fout << "@" << idx << "\nD=A\n@" << resolveSegmentBase(seg) << "\nD=M+D\n@R13\nM=D\n";
            fout << "@SP\nAM=M-1\nD=M\n@R13\nA=M\nM=D\n";
        } else if (seg == "temp") {
            fout << "@SP\nAM=M-1\nD=M\n@R" << (5 + idx) << "\nM=D\n";
        } else if (seg == "pointer") {
            fout << "@SP\nAM=M-1\nD=M\n" << (idx == 0 ? "@THIS\nM=D\n" : "@THAT\nM=D\n");
        } else if (seg == "static") {
            fout << "@SP\nAM=M-1\nD=M\n@R" << (16 + idx) << "\nM=D\n";
        }
    } else {
        throw std::runtime_error("translatePushPop called with non-push/pop");
    }
}

void CodeWriter::finish() {
    fout.close();
}
