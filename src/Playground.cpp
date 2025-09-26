#include "Playground.hpp"
#include <fstream>
#include <iostream>
#include <cstdlib>

// Constructor initializes with empty state
Playground::Playground()
    : snippetCode(""), persistentCode("") {}

// Store snippet (this resets every :run)
void Playground::setSnippet(const std::string &snippet)
{
    snippetCode = snippet;
}

// Append persistent code (kept across runs, outside main)
void Playground::addPersistent(const std::string &code)
{
    persistentCode += code + "\n";
}

// Add an extra header (kept across runs)
void Playground::addHeader(const std::string &header)
{
    headers.push_back(header);
}

// Writes a complete C++ source file that represents the session
// This combines:
//   - always-included headers
//   - user-added headers
//   - persistent code
//   - and the current snippet wrapped in main()
void Playground::writeSessionToFile() const
{
    std::ofstream out(tempFile);

    // Core includes
    out << "#include <bits/stdc++.h>\n";
    out << "using namespace std;\n";

    // User headers (e.g., vector, map)
    for (const auto &h : headers)
    {
        out << "#include <" << h << ">\n";
    }
    out << "\n";

    // Persistent code (functions, globals, etc.)
    out << persistentCode << "\n";

    // Snippet wrapped inside main()
    out << "int main() {\n";
    out << snippetCode << "\n";
    out << "    return 0;\n";
    out << "}\n";

    out.close();
}

// Compiles the session file into an executable
bool Playground::compile(const std::string &outputFile)
{
    writeSessionToFile();

    // Build compilation command
    std::string command = "g++ -std=c++20 -Wall " + tempFile + " -o " + outputFile;

    // Run the command
    int result = std::system(command.c_str());

    // Return success/failure
    return result == 0;
}

// Runs the compiled binary
bool Playground::run(const std::string &outputFile) const
{
    std::string command = "./" + outputFile;
    int result = std::system(command.c_str());
    return result == 0;
}
