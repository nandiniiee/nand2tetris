#pragma once
#include <fstream>
#include <string>
#include <vector>
#include "SymbolTable.h"
#include "VMWriter.h"
using namespace std;

struct Token {
    string type;
    string value;
};

class CompilationEngine {
private:
    vector<Token> tokens;
    int index;
    string className;
    SymbolTable symbolTable;
    VMWriter vm;

    
    int ifCount;
    int whileCount;

    
    Token peek();
    Token advance();
    bool is(const string &val);
    void expect(const string &val);

    
    void compileClassVarDec();
    void compileSubroutine();
    void compileParameterList();
    void compileVarDec();

    
    void compileStatements();
    void compileLet();
    void compileIf();
    void compileWhile();
    void compileDo();
    void compileReturn();

    
    void compileExpression();
    void compileTerm();
    int compileExpressionList();

public:
    CompilationEngine(const vector<Token> &toks, const string &outFile);
    void compileClass();
};
