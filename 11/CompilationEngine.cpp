#include "CompilationEngine.h"
#include <stdexcept>
#include <iostream>
#include <string>

using namespace std;


static string kindToSegment(const string &kind) {
    if (kind == "var") return "local";
    if (kind == "arg") return "argument";
    if (kind == "field") return "this";
    if (kind == "static") return "static";
    return kind;
}


Token CompilationEngine::peek() { return tokens[index]; }
Token CompilationEngine::advance() { return tokens[index++]; }
bool CompilationEngine::is(const string &val) { return index < (int)tokens.size() && peek().value == val; }

void CompilationEngine::expect(const string &val) {
    if (!is(val))
        throw runtime_error("Expected '" + val + "', got '" +
                            (index < (int)tokens.size() ? tokens[index].value : string("<EOF>")) + "'");
    advance();
}


CompilationEngine::CompilationEngine(const vector<Token> &toks, const string &outFile)
    : tokens(toks), index(0), vm(outFile), ifCount(0), whileCount(0) {}


void CompilationEngine::compileClass() {
    expect("class");
    className = advance().value;
    expect("{");

    while (is("static") || is("field"))
        compileClassVarDec();
    while (is("constructor") || is("function") || is("method"))
        compileSubroutine();

    expect("}");
    vm.close();
}


void CompilationEngine::compileClassVarDec() {
    string kind = advance().value;
    string type = advance().value;
    string name = advance().value;
    symbolTable.define(name, type, kind);

    while (is(",")) {
        advance();
        name = advance().value;
        symbolTable.define(name, type, kind);
    }
    expect(";");
}


void CompilationEngine::compileSubroutine() {
    string subKind = advance().value;
    advance(); // return type
    string subName = advance().value;

    
    ifCount = 0;
    whileCount = 0;

    symbolTable.startSubroutine();

    if (subKind == "method")
        symbolTable.define("this", className, "arg");

    expect("(");
    compileParameterList();
    expect(")");

    expect("{");
    while (is("var"))
        compileVarDec();

    int nLocals = symbolTable.varCount("var");
    vm.writeFunction(className + "." + subName, nLocals);

    if (subKind == "constructor") {
        int nFields = symbolTable.varCount("field");
        vm.writePush("constant", nFields);
        vm.writeCall("Memory.alloc", 1);
        vm.writePop("pointer", 0);
    } else if (subKind == "method") {
        vm.writePush("argument", 0);
        vm.writePop("pointer", 0);
    }

    compileStatements();
    expect("}");
}


void CompilationEngine::compileParameterList() {
    if (is(")")) return;

    string type = advance().value;
    string name = advance().value;
    symbolTable.define(name, type, "arg");

    while (is(",")) {
        advance();
        type = advance().value;
        name = advance().value;
        symbolTable.define(name, type, "arg");
    }
}


void CompilationEngine::compileVarDec() {
    expect("var");
    string type = advance().value;
    string name = advance().value;
    symbolTable.define(name, type, "var");

    while (is(",")) {
        advance();
        name = advance().value;
        symbolTable.define(name, type, "var");
    }
    expect(";");
}


void CompilationEngine::compileStatements() {
    while (true) {
        if (is("let")) compileLet();
        else if (is("if")) compileIf();
        else if (is("while")) compileWhile();
        else if (is("do")) compileDo();
        else if (is("return")) compileReturn();
        else break;
    }
}


void CompilationEngine::compileLet() {
    expect("let");
    string name = advance().value;

    bool isArray = false;
    if (is("[")) {
        isArray = true;
        expect("[");
        compileExpression();
        expect("]");
        vm.writePush(kindToSegment(symbolTable.kindOf(name)), symbolTable.indexOf(name));
        vm.writeArithmetic("add");
    }

    expect("=");
    compileExpression();
    expect(";");

    if (isArray) {
        vm.writePop("temp", 0);
        vm.writePop("pointer", 1);
        vm.writePush("temp", 0);
        vm.writePop("that", 0);
    } else {
        vm.writePop(kindToSegment(symbolTable.kindOf(name)), symbolTable.indexOf(name));
    }
}


void CompilationEngine::compileIf() {
    int idx = ifCount++;
    string falseLabel = "IF_FALSE" + to_string(idx);
    string endLabel = "IF_END" + to_string(idx);

    expect("if");
    expect("(");
    compileExpression();
    expect(")");

    
    vm.writeArithmetic("not");
    vm.writeIf(falseLabel);

    expect("{");
    compileStatements();
    expect("}");

    if (is("else")) {
        vm.writeGoto(endLabel);
        vm.writeLabel(falseLabel);
        advance();
        expect("{");
        compileStatements();
        expect("}");
        vm.writeLabel(endLabel);
    } else {
        vm.writeLabel(falseLabel);
    }
}


void CompilationEngine::compileWhile() {
    int idx = whileCount++;
    string expLabel = "WHILE_EXP" + to_string(idx);
    string endLabel = "WHILE_END" + to_string(idx);

    expect("while");
    expect("(");
    vm.writeLabel(expLabel);
    compileExpression();
    expect(")");

    
    vm.writeArithmetic("not");
    vm.writeIf(endLabel);

    expect("{");
    compileStatements();
    expect("}");

    vm.writeGoto(expLabel);
    vm.writeLabel(endLabel);
}


void CompilationEngine::compileDo() {
    expect("do");
    string name = advance().value;
    int nArgs = 0;

    if (is(".")) {
        advance();
        string subName = advance().value;
        string kind = symbolTable.kindOf(name);
        if (kind != "" && kind != "NONE") {
            string type = symbolTable.typeOf(name);
            vm.writePush(kindToSegment(kind), symbolTable.indexOf(name));
            name = type + "." + subName;
            nArgs = 1;
        } else {
            name = name + "." + subName;
        }
    } else {
        vm.writePush("pointer", 0);
        name = className + "." + name;
        nArgs = 1;
    }

    expect("(");
    nArgs += compileExpressionList();
    expect(")");
    expect(";");

    vm.writeCall(name, nArgs);
    vm.writePop("temp", 0);
}


void CompilationEngine::compileReturn() {
    expect("return");
    if (!is(";"))
        compileExpression();
    else
        vm.writePush("constant", 0);
    expect(";");
    vm.writeReturn();
}


void CompilationEngine::compileExpression() {
    compileTerm();
    while (is("+") || is("-") || is("*") || is("/") ||
           is("&") || is("|") || is("<") || is(">") || is("=")) {
        string op = advance().value;
        compileTerm();

        if (op == "+") vm.writeArithmetic("add");
        else if (op == "-") vm.writeArithmetic("sub");
        else if (op == "*") vm.writeCall("Math.multiply", 2);
        else if (op == "/") vm.writeCall("Math.divide", 2);
        else if (op == "&") vm.writeArithmetic("and");
        else if (op == "|") vm.writeArithmetic("or");
        else if (op == "<") vm.writeArithmetic("lt");
        else if (op == ">") vm.writeArithmetic("gt");
        else if (op == "=") vm.writeArithmetic("eq");
    }
}


void CompilationEngine::compileTerm() {
    Token t = advance();

    if (t.type == "integerConstant") {
        vm.writePush("constant", stoi(t.value));
    }
    else if (t.type == "stringConstant") {
        string s = t.value;
        vm.writePush("constant", (int)s.length());
        vm.writeCall("String.new", 1);
        for (char c : s) {
            vm.writePush("constant", (int)c);
            vm.writeCall("String.appendChar", 2);
        }
    }
    else if (t.value == "true") {
        vm.writePush("constant", 0);
        vm.writeArithmetic("not");
    }
    else if (t.value == "false" || t.value == "null") {
        vm.writePush("constant", 0);
    }
    else if (t.value == "this") {
        vm.writePush("pointer", 0);
    }
    else if (t.type == "identifier") {
        string name = t.value;
        if (is("[")) {
            expect("[");
            compileExpression();
            expect("]");
            vm.writePush(kindToSegment(symbolTable.kindOf(name)), symbolTable.indexOf(name));
            vm.writeArithmetic("add");
            vm.writePop("pointer", 1);
            vm.writePush("that", 0);
        }
        else if (is("(") || is(".")) {
            string callName = name;
            if (is(".")) {
                advance();
                callName += "." + advance().value;
            }
            expect("(");
            int nArgs = compileExpressionList();
            expect(")");
            vm.writeCall(callName, nArgs);
        }
        else {
            vm.writePush(kindToSegment(symbolTable.kindOf(name)), symbolTable.indexOf(name));
        }
    }
    else if (t.value == "(") {
        compileExpression();
        expect(")");
    }
    else if (t.value == "-" || t.value == "~") {
        string op = t.value;
        compileTerm();
        if (op == "-") vm.writeArithmetic("neg");
        else vm.writeArithmetic("not");
    }
}


int CompilationEngine::compileExpressionList() {
    int n = 0;
    if (!is(")")) {
        compileExpression();
        ++n;
        while (is(",")) {
            advance();
            compileExpression();
            ++n;
        }
    }
    return n;
}
