#include "fortrend/math/trigonometry.h"

#include <gtest/gtest.h>

#include <cmath>
#include <limits>
#include <numbers>

using namespace fortrend::math;


TEST(TrigonometryTests, DegreesToRadians)
{
    EXPECT_NEAR(
        toRadians(180.0),
        std::numbers::pi,
        1e-14);
}


TEST(TrigonometryTests, RadiansToDegrees)
{
    EXPECT_NEAR(
        toDegrees(std::numbers::pi / 2.0),
        90.0,
        1e-12);
}


TEST(TrigonometryTests, WrapNegativeAngle)
{
    EXPECT_NEAR(
        wrapRadians(toRadians(-30.0)),
        toRadians(330.0),
        1e-12);
}


TEST(TrigonometryTests, WrapPositiveAngle)
{
    EXPECT_NEAR(
        wrapRadians(toRadians(450.0)),
        toRadians(90.0),
        1e-12);
}


TEST(TrigonometryTests, WrapFullTurn)
{
    EXPECT_DOUBLE_EQ(
        wrapRadians(2.0 * std::numbers::pi),
        0.0);
}


TEST(RotationTests, RotatePositiveNinetyDegrees)
{
    const SVector3 vValue{ 3.0, 4.0, 7.0 };

    const SVector3 vResult =
        rotateAroundZ(vValue, toRadians(90.0));

    EXPECT_NEAR(vResult.dX, -4.0, 1e-12);
    EXPECT_NEAR(vResult.dY, 3.0, 1e-12);
    EXPECT_DOUBLE_EQ(vResult.dZ, 7.0);
}


TEST(RotationTests, RotateNegativeNinetyDegrees)
{
    const SVector3 vValue{ 3.0, 4.0, 7.0 };

    const SVector3 vResult =
        rotateAroundZ(vValue, toRadians(-90.0));

    EXPECT_NEAR(vResult.dX, 4.0, 1e-12);
    EXPECT_NEAR(vResult.dY, -3.0, 1e-12);
    EXPECT_DOUBLE_EQ(vResult.dZ, 7.0);
}


TEST(RotationTests, PreserveLengthAndInverse)
{
    const SVector3 vValue{ 3.0, 4.0, 7.0 };

    for (int iDegrees = -720;
        iDegrees <= 720;
        ++iDegrees)
    {
        SCOPED_TRACE(iDegrees);

        const double dAngle =
            toRadians(iDegrees);

        const SVector3 vRotated =
            rotateAroundZ(vValue, dAngle);

        EXPECT_NEAR(
            length(vRotated),
            length(vValue),
            1e-12);

        const SVector3 vRestored =
            rotateAroundZ(vRotated, -dAngle);

        EXPECT_NEAR(vRestored.dX, 3.0, 1e-12);
        EXPECT_NEAR(vRestored.dY, 4.0, 1e-12);
        EXPECT_DOUBLE_EQ(vRestored.dZ, 7.0);
    }
}


TEST(HeadingTests, AllQuadrants)
{
    const SVector3 vValues[]{
        { 1.0,  1.0, 0.0},
        {-1.0,  1.0, 0.0},
        {-1.0, -1.0, 0.0},
        { 1.0, -1.0, 0.0}
    };

    const double dExpected[]{
        45.0,
        135.0,
        -135.0,
        -45.0
    };

    for (int iIndex = 0;
        iIndex < 4;
        ++iIndex)
    {
        double dAngle = 0.0;

        ASSERT_TRUE(
            tryHeadingXY(
                vValues[iIndex],
                dAngle));

        EXPECT_NEAR(
            toDegrees(dAngle),
            dExpected[iIndex],
            1e-12);
    }
}


TEST(HeadingTests, RejectInvalidProjection)
{
    const double dNaN =
        std::numeric_limits<double>::quiet_NaN();

    const SVector3 vValues[]{
        {0.0, 0.0, 0.0},
        {0.0, 0.0, 5.0},
        {dNaN, 1.0, 0.0}
    };

    for (const SVector3& vValue : vValues)
    {
        double dAngle = 123.0;

        EXPECT_FALSE(
            tryHeadingXY(vValue, dAngle));

        EXPECT_DOUBLE_EQ(dAngle, 123.0);
    }
}


TEST(OrbitTests, KnownPosition)
{
    const SVector3 vOffset = orbitOffset(
        10.0,
        toRadians(45.0),
        toRadians(30.0));

    const double dExpectedXY =
        10.0 * std::sqrt(6.0) / 4.0;

    EXPECT_NEAR(
        vOffset.dX,
        dExpectedXY,
        1e-12);

    EXPECT_NEAR(
        vOffset.dY,
        dExpectedXY,
        1e-12);

    EXPECT_NEAR(vOffset.dZ, 5.0, 1e-12);
}


TEST(OrbitTests, PreserveRadius)
{
    constexpr double dRadius = 10.0;

    for (int iAzimuth = 0;
        iAzimuth < 360;
        iAzimuth += 15)
    {
        for (int iElevation = -80;
            iElevation <= 80;
            iElevation += 10)
        {
            const SVector3 vOffset = orbitOffset(
                dRadius,
                toRadians(iAzimuth),
                toRadians(iElevation));

            EXPECT_NEAR(
                length(vOffset),
                dRadius,
                1e-12);
        }
    }
}