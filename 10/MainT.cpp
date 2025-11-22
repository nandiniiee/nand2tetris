// Reads a .jack file or all .jack files in a directory
// Generates <tokens> ... </tokens> XML output for each

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <unordered_set>
#include <cctype>
#include <stdexcept>
#include <dirent.h>
#include <sys/stat.h>
using namespace std;

const unordered_set<string> JACK_KEYWORDS = {
    "class", "constructor", "function", "method", "field", "static", "var",
    "int", "char", "boolean", "void", "true", "false", "null", "this",
    "let", "do", "if", "else", "while", "return"};

const unordered_set<char> JACK_SYMBOLS = {
    '{', '}', '(', ')', '[', ']', '.', ';', ',', '+', '-', '*', '/', '&', '|', '<', '>', '=', '~'};

bool isDirectory(const string &path)
{
    struct stat st;
    if (stat(path.c_str(), &st) != 0)
        return false;
    return S_ISDIR(st.st_mode);
}

bool hasJackExtension(const string &name)
{
    size_t pos = name.rfind('.');
    return (pos != string::npos && name.substr(pos) == ".jack");
}

string stripExtension(const string &path)
{
    size_t pos = path.rfind('.');
    if (pos == string::npos)
        return path;
    return path.substr(0, pos);
}

vector<string> getJackFiles(const string &dir)
{
    vector<string> files;
    DIR *dp = opendir(dir.c_str());
    if (!dp)
        throw runtime_error("Cannot open directory: " + dir);
    dirent *entry;
    while ((entry = readdir(dp)))
    {
        string name = entry->d_name;
        string full = dir + "/" + name;
        struct stat st;
        if (stat(full.c_str(), &st) == 0 && S_ISREG(st.st_mode) && hasJackExtension(name))
            files.push_back(full);
    }
    closedir(dp);
    return files;
}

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
        else if (input[i] == '"')
        {
            output.push_back(input[i++]);
            while (i < input.size())
            {
                output.push_back(input[i]);
                if (input[i] == '"' && input[i - 1] != '\\')
                {
                    ++i;
                    break;
                }
                ++i;
            }
        }
        else
        {
            output.push_back(input[i++]);
        }
    }
    return output;
}

enum TokenKind
{
    TK_KEYWORD,
    TK_SYMBOL,
    TK_IDENTIFIER,
    TK_INT,
    TK_STRING
};

struct Token
{
    TokenKind kind;
    string value;
};

string xmlEscape(const string &text)
{
    string res;
    for (char c : text)
    {
        switch (c)
        {
        case '<':
            res += "&lt;";
            break;
        case '>':
            res += "&gt;";
            break;
        case '&':
            res += "&amp;";
            break;
        default:
            res.push_back(c);
        }
    }
    return res;
}

vector<Token> tokenize(const string &text)
{
    vector<Token> result;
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

void writeXml(const string &outPath, const vector<Token> &toks)
{
    ofstream out(outPath);
    if (!out.is_open())
        throw runtime_error("Cannot open output file: " + outPath);
    out << "<tokens>\n";
    for (const auto &tk : toks)
    {
        switch (tk.kind)
        {
        case TK_KEYWORD:
            out << "<keyword> " << xmlEscape(tk.value) << " </keyword>\n";
            break;
        case TK_SYMBOL:
            out << "<symbol> " << xmlEscape(tk.value) << " </symbol>\n";
            break;
        case TK_IDENTIFIER:
            out << "<identifier> " << xmlEscape(tk.value) << " </identifier>\n";
            break;
        case TK_INT:
            out << "<integerConstant> " << xmlEscape(tk.value) << " </integerConstant>\n";
            break;
        case TK_STRING:
            out << "<stringConstant> " << xmlEscape(tk.value) << " </stringConstant>\n";
            break;
        }
    }
    out << "</tokens>\n";
}

int main(int argc, char *argv[])
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    if (argc != 2)
    {
        cerr << "Usage: " << argv[0] << " <file.jack> | <directory>\n";
        return 1;
    }

    string path = argv[1];
    vector<string> files;

    try
    {
        if (isDirectory(path))
        {
            files = getJackFiles(path);
            if (files.empty())
            {
                cerr << "No .jack files found in directory.\n";
                return 2;
            }
        }
        else
        {
            if (!hasJackExtension(path))
            {
                cerr << "Provided file is not a .jack file.\n";
                return 3;
            }
            files.push_back(path);
        }

        for (const string &f : files)
        {
            string content = readFile(f);
            string noComments = removeComments(content);
            auto toks = tokenize(noComments);
            string outName = stripExtension(f) + "B.xml";
            writeXml(outName, toks);
            cout << "Generated: " << outName << "\n";
        }
    }
    catch (const exception &e)
    {
        cerr << "Error: " << e.what() << "\n";
        return 4;
    }

    return 0;
}
