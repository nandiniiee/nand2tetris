#include "Parser.h"
#include "CodeWriter.h"
#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>
#include <sys/types.h>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>

// get extension (".vm", ".asm", etc.)
static std::string fileExtension(const std::string &path) {
    size_t pos = path.find_last_of('.');
    return (pos == std::string::npos) ? "" : path.substr(pos);
}

// get base name without extension
static std::string baseName(const std::string &path) {
    size_t pos = path.find_last_of("/\\");
    std::string file = (pos == std::string::npos) ? path : path.substr(pos + 1);
    size_t dot = file.find_last_of('.');
    return (dot == std::string::npos) ? file : file.substr(0, dot);
}

// check if path is a directory
static bool isDirectory(const std::string &path) {
    struct stat s;
    if (stat(path.c_str(), &s) == 0) {
        return (s.st_mode & S_IFDIR);
    }
    return false;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: VMTranslator <inputfile.vm | inputdir>" << std::endl;
        return 1;
    }

    std::string input = argv[1];
    std::vector<std::string> vmFiles;
    std::string asmOutput;

    if (!isDirectory(input)) {
        // single file
        if (fileExtension(input) != ".vm") {
            std::cerr << "Error: Expected a .vm file" << std::endl;
            return 1;
        }
        vmFiles.push_back(input);
        asmOutput = input.substr(0, input.find_last_of('.')) + ".asm";
    } else {
        // directory: collect .vm files
        DIR *dir = opendir(input.c_str());
        if (!dir) {
            std::cerr << "Error: Cannot open directory " << input << std::endl;
            return 1;
        }

        struct dirent *entry;
        while ((entry = readdir(dir)) != nullptr) {
            std::string filename = entry->d_name;
            if (fileExtension(filename) == ".vm") {
                vmFiles.push_back(input + "/" + filename);
            }
        }
        closedir(dir);

        if (vmFiles.empty()) {
            std::cerr << "No .vm files found in directory: " << input << std::endl;
            return 1;
        }

        asmOutput = input + "/" + baseName(input) + ".asm";
    }

    try {
        CodeWriter writer(asmOutput);

        for (const auto &vmFile : vmFiles) {
            Parser parser(vmFile);

            while (parser.hasMoreCommands()) {
                parser.advance();
                Parser::CommandType type = parser.commandType();

                switch (type) {
                    case Parser::C_ARITHMETIC:
                        writer.translateArithmetic(parser.arg1());
                        break;
                    case Parser::C_PUSH:
                    case Parser::C_POP:
                        writer.translatePushPop(type, parser.arg1(), parser.arg2());
                        break;
                    // LABEL, GOTO, FUNCTION, etc. can be added later
                    default:
                        break;
                }
            }
        }

        writer.finish();
        std::cout << "Translation completed. Output written to " << asmOutput << std::endl;

    } catch (const std::exception &ex) {
        std::cerr << "Fatal error: " << ex.what() << std::endl;
        return 1;
    }

    return 0;
}
