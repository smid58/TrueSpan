#include <chrono>
#include <exception>
#include <iostream>
#include <string>

#include "truespan/FocusSession.h"

using namespace truespan;

TimePoint currentTime()
{
    return std::chrono::floor<std::chrono::seconds>(std::chrono::system_clock::now());
}

int main()
{
    FocusSession session;
    std::string title;
    std::string line;

    std::cout << "What do I want to work on?\n> ";
    std::getline(std::cin, title);

    std::cout << "For how many minutes?\n> ";
    std::getline(std::cin, line);
    session.start(title, std::chrono::minutes(std::stoi(line)), currentTime());

    while (session.isRunning() && std::cout << "> " && std::getline(std::cin, line))
    {
        try
        {
            if (line == "pause") 
            {
                session.pause(currentTime());
                std::cout << "Paused\n";
            }

            else if (line == "resume")
            {
                session.resume(currentTime());
                std::cout << "Resumed\n";
            }

            else if (line == "finish") 
            {
                std::chrono::seconds result = session.finish(currentTime());
                std::cout << "Effective time: " << result.count() << " s\n";
            }

            else {std::cout << "Unknown command\n";}
        }

        catch (const std::exception &e)
        {
            std::cout << e.what() << "\n";
        }
    }
}