#include "Playground.hpp"
#include <iostream>

int main(int argc, char *argv[])
{
    // Expecting snippet as command-line argument
    if (argc < 2)
    {
        std::cerr << "Usage: cpp-playground \"<snippet>\"\n";
        return 1;
    }

    // The snippet is the second argument (argv[1])
    std::string snippet = argv[1];

    // Create Playground instance with the snippet
    Playground pg(snippet);

    // Step 1: Compile
    if (!pg.compile())
    {
        std::cerr << "Compilation failed.\n";
        return 1;
    }

    // Step 2: Run
    if (!pg.run())
    {
        std::cerr << "Execution failed.\n";
        return 1;
    }

    return 0;
}
