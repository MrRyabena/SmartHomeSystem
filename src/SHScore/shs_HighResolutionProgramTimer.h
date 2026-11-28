#pragma once

#include "shs_HighResolutionProgramTime.h"


namespace shs
{
    class HighResolutionProgramTimer;
}


class shs::HighResolutionProgramTimer : public shs::HighResolutionProgramTime
{
public:
    /**
     * @brief Constructs a high-resolution program timer with the specified timeout.
     * @param timeout Timeout value in microseconds.
     */
    explicit HighResolutionProgramTimer(const shs::t::shs_time_t timeout)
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
     * @param timeout Timeout value in microseconds.
     */
    void setTimeout(const shs::t::shs_time_t timeout) { m_timeout = timeout; }

    /**
     * @brief Returns the current timeout value.
     * @return Timeout value in microseconds.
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
        return microseconds() >= m_timeout;
    }
};
