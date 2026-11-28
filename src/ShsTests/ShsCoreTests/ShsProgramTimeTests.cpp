#include <chrono>
#include <thread>

#include <gtest/gtest.h>

#include <shs_ProgramTime.h>

using namespace std::chrono_literals;

TEST(ProgramTimeTests, MillisecondsReportsElapsedMilliseconds)
{
    shs::ProgramTime timer;
    std::this_thread::sleep_for(15ms);
    EXPECT_GE(timer.milliseconds(), 10);
}

TEST(ProgramTimeTests, SecondsReportsElapsedSeconds)
{
    shs::ProgramTime timer;
    std::this_thread::sleep_for(1050ms);
    EXPECT_GE(timer.seconds(), 1);
}

TEST(ProgramTimeTests, ResetRestartsElapsedTime)
{
    shs::ProgramTime timer;
    std::this_thread::sleep_for(15ms);
    const auto elapsed_before_reset = timer.milliseconds();

    timer.reset();
    EXPECT_LT(timer.milliseconds(), elapsed_before_reset);
}

TEST(ProgramTimeTests, SMicrosecondsReportsCurrentTime)
{
    const auto start = shs::ProgramTime::s_microseconds();
    std::this_thread::sleep_for(2ms);
    EXPECT_GT(shs::ProgramTime::s_microseconds(), start);
}

TEST(ProgramTimeTests, SMillisecondsReportsCurrentTime)
{
    const auto start = shs::ProgramTime::s_milliseconds();
    std::this_thread::sleep_for(2ms);
    EXPECT_GT(shs::ProgramTime::s_milliseconds(), start);
}

TEST(ProgramTimeTests, SSecondsReportsCurrentTime)
{
    const auto start = shs::ProgramTime::s_seconds();
    std::this_thread::sleep_for(1050ms);
    EXPECT_GT(shs::ProgramTime::s_seconds(), start);
}
