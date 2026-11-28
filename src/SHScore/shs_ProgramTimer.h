#pragma once

/*
  Last update: v2.1.0
  Versions:
    v2.1.0 — created.
    v2.3.0 — updated docs.
*/

#include "shs_ProgramTime.h"
#include "shs_types.h"

namespace shs
{
    class ProgramTimer;
}


/**
 * @brief One-shot timeout helper built on top of shs::ProgramTime.
 */
class shs::ProgramTimer : public shs::ProgramTime
{
public:

#ifdef SHS_SF_UNUSE_STL
    static constexpr auto MAX_TIMEOUT = UINT32_MAX;
#else
    static constexpr auto MAX_TIMEOUT = std::numeric_limits<shs::t::shs_time_t>::max();
#endif

    /**
     * @brief Constructs a program timer with the specified timeout and resolution.
     * @param timeout Timeout value.
     * @param resolution Timer resolution. Default is milliseconds.
     */
    explicit ProgramTimer(const shs::t::shs_time_t timeout)
        : m_timeout(timeout)
    {}

    /**
     * @brief Checks if the timer has expired. If expired, the timer is automatically reset.
     * @return True if the timer has expired, false otherwise.
     * @note The timer is reset upon expiration, so subsequent calls will check for the next timeout interval.
     */
    bool check()
    {
        auto flag = m_check();
        if (flag) reset();
        return flag;
    }

    /**
     * @brief Returns true while the timer is not expired.
     * @return True if the timer is active, false if it has expired.
     * @note This operator does not reset the timer, so it can be used for non-destructive checks.
     */
    bool expired() const { return m_check(); }


    /**
     * @brief Returns true while the timer is not expired.
     * @return True if the timer is active, false if it has expired.
     * @note This operator does not reset the timer, so it can be used for non-destructive checks.
     */
    operator bool() const { return m_check(); }


    /**
     * @brief Sets the timeout value.
     * @param timeout Timeout value.
     */
    void setTimeout(const shs::t::shs_time_t timeout) { m_timeout = timeout; }

    /**
     * @brief Returns the current timeout value.
     * @return Timeout value.
     */
    shs::t::shs_time_t getTimeout() const { return m_timeout; }

private:
    shs::t::shs_time_t m_timeout;

    /**
     * @brief Checks if the timer has expired based on the current resolution.
     * @return True if the timer has expired, false otherwise.
     * @note This function does not reset the timer, so it can be used for non-destructive checks.
     */
    bool m_check() const
    {
        return milliseconds() >= m_timeout;
    }
};
