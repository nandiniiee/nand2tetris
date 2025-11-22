
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <stdexcept>
#include <dirent.h>
#include <sys/stat.h>
#include "CompilationEngine.h"
#include "Tokenizer.h"  

using namespace std;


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

vector<string> getJackFiles(const string &dir)
{
    vector<string> files;
    DIR *dp = opendir(dir.c_str());
    if (!dp)
    {
        cerr << "Cannot open directory: " << dir << endl;
        return files;
    }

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

string changeExtension(const string &path, const string &newExt)
{
    size_t pos = path.rfind('.');
    if (pos == string::npos)
        return path + newExt;
    return path.substr(0, pos) + newExt;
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

    for (const string &file : files)
    {
        cout << "Compiling: " << file << endl;

        try
        {
            string content = readFile(file);
            string clean = removeComments(content);
            auto rawTokens = tokenize(clean);

            
            vector<Token> tokens;
            for (auto &tk : rawTokens)
            {
                string tType;
                switch (tk.kind)
                {
                case TK_KEYWORD:
                    tType = "keyword";
                    break;
                case TK_SYMBOL:
                    tType = "symbol";
                    break;
                case TK_IDENTIFIER:
                    tType = "identifier";
                    break;
                case TK_INT:
                    tType = "integerConstant";
                    break;
                case TK_STRING:
                    tType = "stringConstant";
                    break;
                }
                tokens.push_back({tType, tk.value});
            }

            
            size_t slash = file.find_last_of("/\\");
            string directory = (slash == string::npos) ? "./" : file.substr(0, slash + 1);
            string outFile = directory + "Main.vm";

            CompilationEngine engine(tokens, outFile);
            engine.compileClass();

            cout << "✅ Compiled successfully -> " << outFile << "\n";
        }
        catch (const exception &e)
        {
            cerr << "Error while compiling " << file << ": " << e.what() << endl;
        }
    }

    return 0;
}
