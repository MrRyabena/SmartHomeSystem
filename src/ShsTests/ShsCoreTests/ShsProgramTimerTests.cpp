#include <chrono>
#include <thread>

#include <gtest/gtest.h>

#include <shs_ProgramTimer.h>

using namespace std::chrono_literals;

TEST(ProgramTimerTests, GetTimeoutReturnsConfiguredTimeout)
{
    shs::ProgramTimer timer(100);
    EXPECT_EQ(timer.getTimeout(), 100);
}

TEST(ProgramTimerTests, SetTimeoutChangesConfiguredTimeout)
{
    shs::ProgramTimer timer(100);
    timer.setTimeout(20);
    EXPECT_EQ(timer.getTimeout(), 20);
}

TEST(ProgramTimerTests, ExpiredChangesAfterTimeout)
{
    shs::ProgramTimer timer(20);
    EXPECT_FALSE(timer.expired());
    std::this_thread::sleep_for(30ms);
    EXPECT_TRUE(timer.expired());
}

TEST(ProgramTimerTests, BoolConversionReflectsExpirationWithoutReset)
{
    shs::ProgramTimer timer(20);
    std::this_thread::sleep_for(30ms);
    EXPECT_TRUE(static_cast<bool>(timer));
    EXPECT_TRUE(timer.expired());
}

TEST(ProgramTimerTests, CheckReturnsFalseBeforeTimeout)
{
    shs::ProgramTimer timer(100);
    EXPECT_FALSE(timer.check());
}

TEST(ProgramTimerTests, CheckReturnsTrueAndResetsAfterTimeout)
{
    shs::ProgramTimer timer(20);
    std::this_thread::sleep_for(30ms);
    EXPECT_TRUE(timer.check());
    EXPECT_FALSE(timer.expired());
    EXPECT_FALSE(timer.check());
}

TEST(ProgramTimerTests, ResetRestartsTimeout)
{
    shs::ProgramTimer timer(20);
    std::this_thread::sleep_for(30ms);
    ASSERT_TRUE(timer.expired());
    timer.reset();
    EXPECT_FALSE(timer.expired());
}
