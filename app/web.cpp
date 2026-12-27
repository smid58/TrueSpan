#include <algorithm>
#include <chrono>
#include <string>

#include <emscripten/bind.h>

#include "truespan/FocusSession.h"

using namespace truespan;

// Rovnaká funkcia ako v main.cpp.
TimePoint currentTime()
{
    return std::chrono::floor<std::chrono::seconds>(std::chrono::system_clock::now());
}

// Most medzi JavaScriptom a FocusSession. JavaScript nepozná std::chrono,
// preto sem idú len texty a čísla a von idú sekundy ako int.
class WebSession
{
    public:

        void start(const std::string &title, int minutes)
        {
            m_session.start(title, std::chrono::minutes(minutes), currentTime());
        }

        void pause()
        {
            // TODO
        }

        void resume()
        {
            // TODO
        }

        bool isPaused() const
        {
            return false;   // TODO
        }

        // Čistý čas bežiaceho bloku v sekundách.
        int seconds() const
        {
            return 0;       // TODO
        }

        // Ukončí blok a vráti jeho čistý čas v sekundách.
        int finish()
        {
            return 0;       // TODO
        }

        // Súčet za všetky bloky v sekundách.
        int totalSeconds() const
        {
            return 0;       // TODO
        }

    private:

        FocusSession m_session;
};

// Zoznam toho, čo z triedy uvidí JavaScript.
EMSCRIPTEN_BINDINGS(truespan)
{
    emscripten::class_<WebSession>("Session")
        .constructor<>()
        .function("start", &WebSession::start)
        // TODO: ostatné metódy
        ;
}
