#include <chrono>
#include <exception>
#include <iostream>
#include <string>
#include <optional>
#include <cstdlib>

#include "truespan/FocusSession.h"

using namespace truespan;

TimePoint currentTime()
{
    return std::chrono::floor<std::chrono::seconds>(std::chrono::system_clock::now());
}

std::optional<int> readMinutes()
{
    std::string line;

    while (std::cout << "For how many minutes?\n" && std::getline(std::cin, line))
    {
        try
        {
            int minutes = std::stoi(line);
            if (minutes > 0) {return minutes;}
        }

        catch (const std::exception &) {}

        std::cout << "Please enter a positive number\n";
    }

    return std::nullopt;
}

int main()
{
    FocusSession session;
    std::string title;
    std::string line;

    std::cout << "What do I want to work on?\n> ";
    std::getline(std::cin, title);

    std::optional<int> minutes = readMinutes();
    if (!minutes.has_value()) {return EXIT_FAILURE;}

    session.start(title, std::chrono::minutes(*minutes), currentTime());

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

    return EXIT_SUCCESS;
}