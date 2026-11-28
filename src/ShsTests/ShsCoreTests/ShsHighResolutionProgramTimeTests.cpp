#include <chrono>
#include <thread>

#include <gtest/gtest.h>

#include <shs_HighResolutionProgramTime.h>

using namespace std::chrono_literals;

TEST(HighResolutionProgramTimeTests, MicrosecondsReportsElapsedMicroseconds)
{
    shs::HighResolutionProgramTime timer;
    std::this_thread::sleep_for(2ms);
    EXPECT_GE(timer.microseconds(), 1000);
}

TEST(HighResolutionProgramTimeTests, MillisecondsReportsElapsedMilliseconds)
{
    shs::HighResolutionProgramTime timer;
    std::this_thread::sleep_for(15ms);
    EXPECT_GE(timer.milliseconds(), 10);
}

TEST(HighResolutionProgramTimeTests, SecondsReportsElapsedSeconds)
{
    shs::HighResolutionProgramTime timer;
    std::this_thread::sleep_for(1050ms);
    EXPECT_GE(timer.seconds(), 1);
}

TEST(HighResolutionProgramTimeTests, ResetRestartsElapsedTime)
{
    shs::HighResolutionProgramTime timer;
    std::this_thread::sleep_for(15ms);
    const auto elapsed_before_reset = timer.microseconds();
    timer.reset();
    EXPECT_LT(timer.microseconds(), elapsed_before_reset);
}

TEST(HighResolutionProgramTimeTests, SMicrosecondsReportsCurrentTime)
{
    const auto start = shs::HighResolutionProgramTime::s_microseconds();
    std::this_thread::sleep_for(2ms);
    EXPECT_GT(shs::HighResolutionProgramTime::s_microseconds(), start);
}

TEST(HighResolutionProgramTimeTests, SMillisecondsReportsCurrentTime)
{
    const auto start = shs::HighResolutionProgramTime::s_milliseconds();
    std::this_thread::sleep_for(2ms);
    EXPECT_GT(shs::HighResolutionProgramTime::s_milliseconds(), start);
}

TEST(HighResolutionProgramTimeTests, SSecondsReportsCurrentTime)
{
    const auto start = shs::HighResolutionProgramTime::s_seconds();
    std::this_thread::sleep_for(1050ms);
    EXPECT_GT(shs::HighResolutionProgramTime::s_seconds(), start);
}
