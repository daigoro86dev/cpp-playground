#pragma once
#include <string>
#include <vector>

class Playground
{
public:
    Playground();

    // Add user snippet (inside main)
    void setSnippet(const std::string &snippet);

    // Add persistent code (functions, global vars)
    void addPersistent(const std::string &code);

    // Add header (kept across runs)
    void addHeader(const std::string &header);

    // Compile + Run session
    bool compile(const std::string &outputFile = "snippet.out");
    bool run(const std::string &outputFile = "snippet.out") const;

private:
    std::string snippetCode;          // resets per :run
    std::string persistentCode;       // kept across runs
    std::vector<std::string> headers; // additional includes
    std::string tempFile = "snippet.cpp";

    void writeSessionToFile() const;
};
