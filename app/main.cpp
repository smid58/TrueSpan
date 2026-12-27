#include <chrono>
#include <exception>
#include <iostream>
#include <string>
#include <optional>
#include <cstdlib>
#include <sstream>

#include "truespan/FocusSession.h"

using namespace truespan;

TimePoint currentTime()
{
    return std::chrono::floor<std::chrono::seconds>(std::chrono::system_clock::now());
}

std::optional<int> toNumber(const std::string &text)
{
    try {return std::stoi(text);}
    catch (const std::exception &e) {return std::nullopt;}
}

std::optional<int> readMinutes()
{
    std::string line;

    while (std::cout << "For how many minutes?\n" && std::getline(std::cin, line))
    {
        std::optional<int> minutes = toNumber(line);

        if (minutes.has_value() && *minutes > 0) {return *minutes;}

        std::cout << "Please enter a positive number\n";
    }

    return std::nullopt;
}

void runBlock(FocusSession &session)
{
    std::string line;

    while (session.isRunning() && std::cout << "> " && std::getline(std::cin, line))
    {
        try
        {
            std::istringstream input(line);
            std::string command;
            std::string rest;
            input >> command;
            std::getline(input >> std::ws, rest);

            if (command == "pause") 
            {
                session.pause(currentTime());
                std::cout << "Paused\n";
            }

            else if (command == "resume")
            {
                session.resume(currentTime());
                std::cout << "Resumed\n";
            }

            else if (command == "finish") 
            {
                std::chrono::seconds result = session.finish(currentTime());
                std::cout << "Effective time: " << result.count() << " s\n";
            }

            else if (command == "add")
            {
                session.current().checklist().add(rest);
                std::cout << "Successfully added " << rest << "\n";
            }

            else if (command == "done")
            {
                std::optional<int> number = toNumber(rest);

                if (!number.has_value()) {std::cout << "Please enter the number of a task, for example: done 1\n";}

                else 
                {
                    session.current().checklist().setDone(*number - 1, true);
                    if (session.current().checklist().isComplete()) {std::cout << "All tasks done, type finish to end the block\n";}
                }
            }

            else if (command == "status")
            {
                int number = 1;

                for (const auto &task : session.current().checklist().items())
                {
                    std::cout << number << ". ";

                    if (task.done) {std::cout << "✅ ";}
                    else {std::cout << "❌ ";}

                    std::cout << task.text << "\n";

                    number++;
                }

                std::cout << "tasks done: " << session.current().checklist().doneCount() << "/" << session.current().checklist().size() << "\n";

                std::chrono::seconds result = session.effectiveTimeSoFar(currentTime());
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

int main()
{
    FocusSession session;
    std::string title;

    while (std::cout << "What do I want to work on?\n> " && std::getline(std::cin, title) && !title.empty())
    {
        std::optional<int> minutes = readMinutes();
        if (!minutes.has_value()) {break;}

        session.start(title, std::chrono::minutes(*minutes), currentTime());
        
        runBlock(session);
    }

    std::cout << "Total Effective Time of Session: " << session.totalEffectiveTime() << "\n";

    return EXIT_SUCCESS;
}