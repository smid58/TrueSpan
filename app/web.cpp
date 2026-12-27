#include <algorithm>
#include <chrono>
#include <string>

#include <emscripten/bind.h>

#include "truespan/FocusSession.h"

using namespace truespan;

TimePoint currentTime()
{
    return std::chrono::floor<std::chrono::seconds>(std::chrono::system_clock::now());
}

class WebSession
{
    public:

        void start(const std::string &title, int minutes)
        {
            m_session.start(title, std::chrono::minutes(minutes), currentTime());
        }

        void pause()
        {
            m_session.pause(currentTime());
        }

        void resume()
        {
            m_session.resume(currentTime());
        }

        bool isPaused() const
        {
            return m_session.isPaused();
        }

        int seconds() const
        {
            return m_session.effectiveTimeSoFar(currentTime()).count();
        }

        int finish()
        {
            TimePoint earliest = m_session.current().interval().start() + std::chrono::seconds(1);
            TimePoint end = std::max(currentTime(), earliest);

            return m_session.finish(end).count();   
        }

        int totalSeconds() const
        {
            return m_session.totalEffectiveTime().count();
        }

    private:

        FocusSession m_session;
};

EMSCRIPTEN_BINDINGS(truespan)
{
    emscripten::class_<WebSession>("Session")
        .constructor<>()
        .function("start", &WebSession::start)
        .function("pause", &WebSession::pause)
        .function("resume", &WebSession::resume)
        .function("isPaused", &WebSession::isPaused)
        .function("seconds", &WebSession::seconds)
        .function("finish", &WebSession::finish)
        .function("totalSeconds", &WebSession::totalSeconds)
        ;
}
