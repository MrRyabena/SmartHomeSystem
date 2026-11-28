#include <chrono>
#include <thread>

#include <gtest/gtest.h>

#include <shs_HighResolutionProgramTimer.h>

using namespace std::chrono_literals;

TEST(HighResolutionProgramTimerTests, GetTimeoutReturnsConfiguredTimeout)
{
    shs::HighResolutionProgramTimer timer(100'000);
    EXPECT_EQ(timer.getTimeout(), 100'000);
}

TEST(HighResolutionProgramTimerTests, SetTimeoutChangesConfiguredTimeout)
{
    shs::HighResolutionProgramTimer timer(100'000);
    timer.setTimeout(20'000);
    EXPECT_EQ(timer.getTimeout(), 20'000);
}

TEST(HighResolutionProgramTimerTests, ExpiredChangesAfterTimeout)
{
    shs::HighResolutionProgramTimer timer(20'000);
    EXPECT_FALSE(timer.expired());
    std::this_thread::sleep_for(30ms);
    EXPECT_TRUE(timer.expired());
}

TEST(HighResolutionProgramTimerTests, BoolConversionReflectsExpirationWithoutReset)
{
    shs::HighResolutionProgramTimer timer(20'000);
    std::this_thread::sleep_for(30ms);
    EXPECT_TRUE(static_cast<bool>(timer));
    EXPECT_TRUE(timer.expired());
}

TEST(HighResolutionProgramTimerTests, CheckReturnsFalseBeforeTimeout)
{
    shs::HighResolutionProgramTimer timer(100'000);
    EXPECT_FALSE(timer.check());
}

TEST(HighResolutionProgramTimerTests, CheckReturnsTrueAndResetsAfterTimeout)
{
    shs::HighResolutionProgramTimer timer(20'000);
    std::this_thread::sleep_for(30ms);
    EXPECT_TRUE(timer.check());
    EXPECT_FALSE(timer.expired());
    EXPECT_FALSE(timer.check());
}

TEST(HighResolutionProgramTimerTests, ResetRestartsTimeout)
{
    shs::HighResolutionProgramTimer timer(20'000);
    std::this_thread::sleep_for(30ms);
    ASSERT_TRUE(timer.expired());
    timer.reset();
    EXPECT_FALSE(timer.expired());
}
