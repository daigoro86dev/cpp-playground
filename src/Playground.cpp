#include "Playground.hpp"
#include <fstream>
#include <iostream>
#include <cstdlib>

// Constructor stores the snippet string
Playground::Playground(const std::string &snippet)
    : snippetCode(snippet) {}

// Writes the snippet into a temporary .cpp file with a full program wrapper
void Playground::writeSnippetToFile() const
{
    std::ofstream out(tempFile);

    // Pre-include everything for convenience (not best practice, but useful for quick tests)
    out << "#include <bits/stdc++.h>\n";
    out << "using namespace std;\n";

    // Insert snippet inside main()
    out << "int main() {\n";
    out << "    " << snippetCode << "\n";
    out << "    return 0;\n";
    out << "}\n";

    out.close();
}

// Compiles the generated snippet.cpp into a binary
bool Playground::compile(const std::string &outputFile)
{
    writeSnippetToFile();

    // g++ command: C++20, warnings enabled
    std::string command = "g++ -std=c++20 -Wall " + tempFile + " -o " + outputFile;

    // Run compilation and return success/failure
    int result = std::system(command.c_str());
    return result == 0;
}

// Runs the compiled program
bool Playground::run(const std::string &outputFile) const
{
    // Simply execute the compiled binary
    std::string command = "./" + outputFile;
    int result = std::system(command.c_str());
    return result == 0;
}
