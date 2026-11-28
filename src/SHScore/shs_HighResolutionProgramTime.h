#pragma once

#include "shs_settings_private.h"

#ifdef SHS_SF_ARDUINO
#include <Arduino.h>
#else
#include <chrono>    
#endif

#include "shs_types.h"

namespace shs
{
    class HighResolutionProgramTime;
}

/**
 * @brief Stopwatch-style utility for measuring elapsed time with high resolution.
 * @note The time resolution is microseconds.
 */
class shs::HighResolutionProgramTime
{
public:
    /**
     * @brief Starts measuring time from the current moment.
     */
    HighResolutionProgramTime() : m_started(m_init()) {}

    /**
     * @brief Resets the start timestamp to the current moment.
     */
    void reset() { m_started = m_init(); }

#ifdef SHS_SF_ARDUINO

    /**
     * @brief Returns elapsed time in microseconds.
     */
    shs::t::shs_time_t microseconds() const { return micros() - m_started; }

    /**
     * @brief Returns elapsed time in milliseconds.
     */
    shs::t::shs_time_t milliseconds() const { return (micros() - m_started) / 1000; }

    /**
     * @brief Returns elapsed time in seconds.
     */
    shs::t::shs_time_t seconds() const { return (micros() - m_started) / 1000000; }

    /**
     * @brief Returns the current system time in microseconds.
     */
    static shs::t::shs_time_t s_microseconds() { return micros(); }

    /**
     * @brief Returns the current system time in milliseconds.
     */
    static shs::t::shs_time_t s_milliseconds() { return millis(); }

    /**
     * @brief Returns the current system time in seconds.
     */
    static shs::t::shs_time_t s_seconds() { return millis() / 1000; }

protected:
    shs::t::shs_time_t m_started;
    const shs::t::shs_time_t m_init() { return micros(); }

#else
    /**
     * @brief Returns elapsed time in microseconds.
     */
    shs::t::shs_time_t microseconds() const { return std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::high_resolution_clock::now() - m_started).count(); }

    /**
     * @brief Returns elapsed time in milliseconds.
     */
    shs::t::shs_time_t milliseconds() const { return std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::high_resolution_clock::now() - m_started).count(); }

    /**
     * @brief Returns elapsed time in seconds.
     */
    shs::t::shs_time_t seconds() const { return std::chrono::duration_cast<std::chrono::seconds>(std::chrono::high_resolution_clock::now() - m_started).count(); }

    /**
     * @brief Returns the current system time in microseconds.
     */
    static shs::t::shs_time_t s_microseconds() { return std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::high_resolution_clock::now().time_since_epoch()).count(); }

    /**
     * @brief Returns the current system time in milliseconds.
     */
    static shs::t::shs_time_t s_milliseconds() { return std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::high_resolution_clock::now().time_since_epoch()).count(); }

    /**
     * @brief Returns the current system time in seconds.
     */
    static shs::t::shs_time_t s_seconds()
    {
        return std::chrono::duration_cast<std::chrono::seconds>(std::chrono::high_resolution_clock::now().time_since_epoch()).count();
    }

protected:
    decltype(std::chrono::high_resolution_clock::now()) m_started;
    const decltype(std::chrono::high_resolution_clock::now()) m_init() { return std::chrono::high_resolution_clock::now(); }

#endif

};
