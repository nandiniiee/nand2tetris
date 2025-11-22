// SymbolTable.h
#pragma once
#include <string>
#include <unordered_map>
using namespace std;

struct Symbol {
    string type;
    string kind;
    int index;
};

class SymbolTable {
private:
    unordered_map<string, Symbol> classScope, subScope;
    unordered_map<string, int> counts;

public:
    SymbolTable();
    void startSubroutine();
    void define(const string& name, const string& type, const string& kind);
    int varCount(const string& kind);
    string kindOf(const string& name);
    string typeOf(const string& name);
    int indexOf(const string& name);
};
