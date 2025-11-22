#include "Tokenizer.h"
#include <fstream>
#include <sstream>
#include <regex>
#include <unordered_set>
#include <cctype>

const unordered_set<string> JACK_KEYWORDS = {
    "class", "constructor", "function", "method", "field", "static", "var",
    "int", "char", "boolean", "void", "true", "false", "null", "this",
    "let", "do", "if", "else", "while", "return"};

const unordered_set<char> JACK_SYMBOLS = {
    '{', '}', '(', ')', '[', ']', '.', ',', ';', '+', '-', '*', '/', '&', '|', '<', '>', '=', '~'};

string readFile(const string &path)
{
    ifstream in(path);
    if (!in.is_open())
        throw runtime_error("Cannot open file: " + path);
    stringstream ss;
    ss << in.rdbuf();
    return ss.str();
}

string removeComments(const string &input)
{
    string output;
    size_t i = 0;
    while (i < input.size())
    {
        if (i + 1 < input.size() && input[i] == '/' && input[i + 1] == '/')
        {
            while (i < input.size() && input[i] != '\n')
                ++i;
        }
        else if (i + 1 < input.size() && input[i] == '/' && input[i + 1] == '*')
        {
            i += 2;
            while (i + 1 < input.size() && !(input[i] == '*' && input[i + 1] == '/'))
                ++i;
            i += 2;
        }
        else
        {
            output.push_back(input[i++]);
        }
    }
    return output;
}

vector<RawToken> tokenize(const string &text)
{
    vector<RawToken> result;
    size_t i = 0, n = text.size();

    auto isIdStart = [](char c)
    { return isalpha((unsigned char)c) || c == '_'; };
    auto isIdPart = [](char c)
    { return isalnum((unsigned char)c) || c == '_'; };

    while (i < n)
    {
        char c = text[i];
        if (isspace((unsigned char)c))
        {
            ++i;
            continue;
        }

        if (JACK_SYMBOLS.count(c))
        {
            result.push_back({TK_SYMBOL, string(1, c)});
            ++i;
            continue;
        }

        if (isdigit((unsigned char)c))
        {
            string num;
            while (i < n && isdigit((unsigned char)text[i]))
                num += text[i++];
            result.push_back({TK_INT, num});
            continue;
        }

        if (isIdStart(c))
        {
            string id;
            while (i < n && isIdPart(text[i]))
                id += text[i++];
            if (JACK_KEYWORDS.count(id))
                result.push_back({TK_KEYWORD, id});
            else
                result.push_back({TK_IDENTIFIER, id});
            continue;
        }

        if (c == '"')
        {
            ++i;
            string strVal;
            while (i < n && text[i] != '"')
                strVal.push_back(text[i++]);
            if (i < n && text[i] == '"')
                ++i;
            result.push_back({TK_STRING, strVal});
            continue;
        }

        ++i;
    }
    return result;
}
