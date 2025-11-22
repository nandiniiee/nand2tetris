#include "Parser.h"
#include "CodeWriter.h"
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include <dirent.h>
#include <sys/stat.h>

// -------- Utility helpers --------

// Check if given path is a valid directory
static bool isDir(const std::string &path) {
    struct stat st{};
    return (stat(path.c_str(), &st) == 0) && (st.st_mode & S_IFDIR);
}

// Check if given path is a regular file
static bool isRegularFile(const std::string &path) {
    struct stat st{};
    return (stat(path.c_str(), &st) == 0) && (st.st_mode & S_IFREG);
}

// Extract filename (without extension) from full path
static std::string baseFileName(const std::string &path) {
    size_t slashPos = path.find_last_of("/\\");
    std::string name = (slashPos == std::string::npos) ? path : path.substr(slashPos + 1);

    size_t dotPos = name.find_last_of('.');
    if (dotPos != std::string::npos) name = name.substr(0, dotPos);

    return name;
}

// Collect all `.vm` files either from a folder or a single file input
static std::vector<std::string> collectVMFiles(const std::string &input) {
    std::vector<std::string> vmFiles;

    if (isDir(input)) {
        DIR *dir = opendir(input.c_str());
        if (!dir) throw std::runtime_error("Cannot open directory: " + input);

        struct dirent *entry;
        while ((entry = readdir(dir)) != nullptr) {
            std::string fname = entry->d_name;
            if (fname.size() > 3 && fname.substr(fname.size() - 3) == ".vm") {
                vmFiles.push_back(input + "/" + fname);
            }
        }
        closedir(dir);
        std::sort(vmFiles.begin(), vmFiles.end());
    } else if (isRegularFile(input) && input.size() > 3 && input.substr(input.size() - 3) == ".vm") {
        vmFiles.push_back(input);
    } else {
        throw std::runtime_error("Given path is neither a valid .vm file nor a directory.");
    }

    if (vmFiles.empty()) throw std::runtime_error("No VM files found in: " + input);
    return vmFiles;
}

// -------- Main Translator --------

int main(int argc, char *argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: VMtranslator <input.vm | folder>\n";
        return 1;
    }

    try {
        std::string inputPath = argv[1];
        auto vmFiles = collectVMFiles(inputPath);

        // Determine output filename
        std::string outputFile;
        if (isDir(inputPath)) {
            size_t slashPos = inputPath.find_last_of("/\\");
            std::string dirName = (slashPos == std::string::npos) ? inputPath : inputPath.substr(slashPos + 1);
            outputFile = inputPath + "/" + dirName + ".asm";
        } else {
            size_t dotPos = inputPath.find_last_of('.');
            outputFile = inputPath.substr(0, dotPos) + ".asm";
        }

        // Initialize CodeWriter
        CodeWriter writer(outputFile);

        // Write bootstrap if input is a folder
        if (isDir(inputPath)) writer.writeInit();

        // Process each .vm file
        for (const auto &vmFile : vmFiles) {
            Parser parser(vmFile);
            writer.setFileName(baseFileName(vmFile));

            while (parser.hasMoreCommands()) {
                CommandType type = parser.commandType();

                switch (type) {
                    case CommandType::C_ARITHMETIC:
                        writer.writeArithmetic(parser.arg1());
                        break;

                    case CommandType::C_PUSH:
                        writer.writePushPop("push", parser.arg1(), parser.arg2());
                        break;

                    case CommandType::C_POP:
                        writer.writePushPop("pop", parser.arg1(), parser.arg2());
                        break;

                    case CommandType::C_LABEL:
                        writer.writeLabel(parser.arg1());
                        break;

                    case CommandType::C_GOTO:
                        writer.writeGoto(parser.arg1());
                        break;

                    case CommandType::C_IF:
                        writer.writeIf(parser.arg1());
                        break;

                    case CommandType::C_FUNCTION:
                        writer.writeFunction(parser.arg1(), parser.arg2());
                        break;

                    case CommandType::C_CALL:
                        writer.writeCall(parser.arg1(), parser.arg2());
                        break;

                    case CommandType::C_RETURN:
                        writer.writeReturn();
                        break;

                    default:
                        // ignore unrecognized command
                        break;
                }

                parser.advance();
            }
        }

        std::cout << "✅ Translation complete! Output: " << outputFile << "\n";
    } 
    catch (const std::exception &e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 2;
    }

    return 0;
}
