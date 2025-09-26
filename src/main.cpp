#include "Playground.hpp"
#include <iostream>
#include <string>

int main()
{
    std::cout << "=== C++ Playground REPL ===\n";
    std::cout << "Type C++ code and press Enter.\n";
    std::cout << "Commands:\n";
    std::cout << "  :run   → Compile & execute current snippet\n";
    std::cout << "  :clear → Clear snippet buffer\n";
    std::cout << "  :exit  → Quit REPL\n\n";

    std::string line;
    std::string buffer;

    while (true)
    {
        std::cout << "cpp> ";
        std::getline(std::cin, line);

        if (line == ":exit" || line == ":quit")
        {
            break;
        }
        else if (line == ":run")
        {
            if (buffer.empty())
            {
                std::cout << "[No code to run]\n";
                continue;
            }

            Playground pg(buffer);
            if (!pg.compile())
            {
                std::cerr << "Compilation failed.\n";
            }
            else
            {
                if (!pg.run())
                {
                    std::cerr << "Execution failed.\n";
                }
            }
            buffer.clear(); // reset after execution
        }
        else if (line == ":clear")
        {
            buffer.clear();
            std::cout << "[Buffer cleared]\n";
        }
        else
        {
            // Append input line to buffer
            buffer += line + "\n";
        }
    }

    std::cout << "Goodbye!\n";
    return 0;
}
