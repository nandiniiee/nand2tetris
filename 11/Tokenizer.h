#pragma once
#include <string>
#include <vector>
using namespace std;

enum TokenKind
{
    TK_KEYWORD,
    TK_SYMBOL,
    TK_IDENTIFIER,
    TK_INT,
    TK_STRING
};

struct RawToken
{
    TokenKind kind;
    string value;
};

// Function declarations
string readFile(const string &path);
string removeComments(const string &input);
vector<RawToken> tokenize(const string &text);
