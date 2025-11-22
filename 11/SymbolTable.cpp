// SymbolTable.cpp
#include "SymbolTable.h"

SymbolTable::SymbolTable() {
    counts = {{"static", 0}, {"field", 0}, {"arg", 0}, {"var", 0}};
}

void SymbolTable::startSubroutine() {
    subScope.clear();
    counts["arg"] = 0;
    counts["var"] = 0;
}

void SymbolTable::define(const string& name, const string& type, const string& kind) {
    Symbol s = {type, kind, counts[kind]++};
    if (kind == "static" || kind == "field")
        classScope[name] = s;
    else
        subScope[name] = s;
}

int SymbolTable::varCount(const string& kind) {
    return counts[kind];
}

string SymbolTable::kindOf(const string& name) {
    if (subScope.count(name)) return subScope[name].kind;
    if (classScope.count(name)) return classScope[name].kind;
    return "NONE";
}

string SymbolTable::typeOf(const string& name) {
    if (subScope.count(name)) return subScope[name].type;
    if (classScope.count(name)) return classScope[name].type;
    return "NONE";
}

int SymbolTable::indexOf(const string& name) {
    if (subScope.count(name)) return subScope[name].index;
    if (classScope.count(name)) return classScope[name].index;
    return -1;
}
