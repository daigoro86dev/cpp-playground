#include "Playground.hpp"
#include <iostream>
#include <string>

int main()
{
    std::cout << "=== C++ Playground REPL (Persistent) ===\n";
    std::cout << "Commands:\n";
    std::cout << "  :run          → Compile & run current snippet\n";
    std::cout << "  :persist      → Add persistent code (outside main)\n";
    std::cout << "  :addheader H  → Add header (e.g. vector)\n";
    std::cout << "  :clear        → Clear current snippet buffer\n";
    std::cout << "  :exit         → Quit\n\n";

    Playground pg;
    std::string line, buffer;

    while (true)
    {
        std::cout << "cpp> ";
        if (!std::getline(std::cin, line))
            break;

        if (line == ":exit" || line == ":quit")
            break;
        else if (line == ":run")
        {
            pg.setSnippet(buffer);
            if (!pg.compile())
                std::cerr << "Compilation failed.\n";
            else
                pg.run();
            buffer.clear();
        }
        else if (line == ":clear")
        {
            buffer.clear();
            std::cout << "[Snippet cleared]\n";
        }
        else if (line == ":persist")
        {
            std::cout << "Enter persistent code (end with a single \".\"):\n";
            std::string code;
            while (std::getline(std::cin, line) && line != ".")
            {
                code += line + "\n";
            }
            pg.addPersistent(code);
        }
        else if (line.rfind(":addheader", 0) == 0)
        {
            std::string header = line.substr(11);
            if (!header.empty())
            {
                pg.addHeader(header);
                std::cout << "[Added header <" << header << ">]\n";
            }
        }
        else
        {
            buffer += line + "\n";
        }
    }

    std::cout << "Goodbye!\n";
    return 0;
}
