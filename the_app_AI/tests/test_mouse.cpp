,#include "mouse.hpp"

#include <gtest/gtest.h>

#include <string>

TEST(MouseTest, StartsAtOrigin)
{
    const app::Mouse mouse("0x1234");
    EXPECT_EQ(mouse.getPosition(), (app::Position{0, 0}));
}

TEST(MouseTest, MoveWithoutWindowFailsAndKeepsPosition)
{
    app::Mouse mouse("");
    const auto r = mouse.moveTo(10, 20);
    ASSERT_FALSE(r.has_value());
    EXPECT_NE(r.error().find("window"), std::string::npos);
    EXPECT_EQ(mouse.getPosition(), (app::Position{0, 0}));
}

TEST(MouseTest, NegativeCoordinatesAreRejected)
{
    app::Mouse mouse("0x1234");
    EXPECT_FALSE(mouse.moveTo(-1, 5).has_value());
    EXPECT_FALSE(mouse.moveTo(5, -1).has_value());
    EXPECT_EQ(mouse.getPosition(), (app::Position{0, 0}));
}

TEST(PositionTest, EqualityComparesBothCoordinates)
{
    EXPECT_EQ((app::Position{3, 4}), (app::Position{3, 4}));
    EXPECT_NE((app::Position{3, 4}), (app::Position{4, 3}));
}
