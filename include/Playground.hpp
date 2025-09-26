#pragma once
#include <string>

// Playground class is responsible for:
// 1. Wrapping a snippet in a small C++ program
// 2. Compiling it with g++
// 3. Running the compiled program
class Playground
{
public:
    // Constructor takes the snippet (the code the user wants to run)
    explicit Playground(const std::string &snippet);

    // Compile the snippet into a binary (default output: "snippet.out")
    bool compile(const std::string &outputFile = "snippet.out");

    // Run the previously compiled binary
    bool run(const std::string &outputFile = "snippet.out") const;

private:
    std::string snippetCode;              // stores the snippet passed by the user
    std::string tempFile = "snippet.cpp"; // file to hold the snippet temporarily

    // Writes snippetCode into a valid C++ program file
    void writeSnippetToFile() const;
};
