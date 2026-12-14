#include "fortrend/math/geometry.h"

#include <gtest/gtest.h>

#include <cmath>
#include <limits>

using namespace fortrend::math;


TEST(StableLengthTests, OrdinaryVector)
{
    const SVector3 vValue{ 3.0, 4.0, 12.0 };

    EXPECT_NEAR(
        length(vValue),
        13.0,
        1e-12);
}


TEST(StableLengthTests, ExtremeScales)
{
    const double dScales[]{
        1e-300,
        1e-200,
        1e-100,
        1e100,
        1e200,
        1e300
    };

    for (const double dScale : dScales)
    {
        SCOPED_TRACE(dScale);

        const SVector3 vValue{
            3.0 * dScale,
            4.0 * dScale,
            0.0
        };

        const double dExpected = 5.0 * dScale;

        const double dResult = length(vValue);

        ASSERT_TRUE(std::isfinite(dResult));

        EXPECT_NEAR(
            dResult / dExpected,
            1.0,
            1e-14);
    }
}


TEST(StableLengthTests, ZeroVector)
{
    EXPECT_DOUBLE_EQ(
        length(SVector3{}),
        0.0);
}


TEST(StableNormalizationTests, ExtremeScales)
{
    const double dScales[]{
        1e-300,
        1e-200,
        1e-100,
        1.0,
        1e100,
        1e200,
        1e300
    };

    for (const double dScale : dScales)
    {
        SCOPED_TRACE(dScale);

        const SVector3 vValue{
            3.0 * dScale,
            4.0 * dScale,
            0.0
        };

        SVector3 vResult{};

        ASSERT_TRUE(
            tryNormalize(vValue, vResult));

        EXPECT_NEAR(vResult.dX, 0.6, 1e-14);
        EXPECT_NEAR(vResult.dY, 0.8, 1e-14);
        EXPECT_NEAR(vResult.dZ, 0.0, 1e-14);

        EXPECT_NEAR(
            length(vResult),
            1.0,
            1e-14);
    }
}


TEST(StableNormalizationTests, LargestComponents)
{
    const double dMax =
        std::numeric_limits<double>::max();

    const SVector3 vValue{
        dMax,
        dMax,
        0.0
    };

    SVector3 vResult{};

    ASSERT_TRUE(
        tryNormalize(vValue, vResult));

    const double dExpected =
        1.0 / std::sqrt(2.0);

    EXPECT_NEAR(
        vResult.dX,
        dExpected,
        1e-14);

    EXPECT_NEAR(
        vResult.dY,
        dExpected,
        1e-14);

    EXPECT_DOUBLE_EQ(vResult.dZ, 0.0);
}


TEST(StableNormalizationTests, SubnormalComponents)
{
    const double dTiny =
        std::numeric_limits<double>::denorm_min();

    const SVector3 vValue{
        dTiny,
        dTiny,
        0.0
    };

    SVector3 vResult{};

    ASSERT_TRUE(
        tryNormalize(vValue, vResult));

    const double dExpected =
        1.0 / std::sqrt(2.0);

    EXPECT_NEAR(
        vResult.dX,
        dExpected,
        1e-14);

    EXPECT_NEAR(
        vResult.dY,
        dExpected,
        1e-14);

    EXPECT_DOUBLE_EQ(vResult.dZ, 0.0);
}


TEST(StableNormalizationTests, RejectZero)
{
    const SVector3 vValue{};

    SVector3 vResult{ 7.0, 8.0, 9.0 };

    EXPECT_FALSE(
        tryNormalize(vValue, vResult));

    EXPECT_DOUBLE_EQ(vResult.dX, 7.0);
    EXPECT_DOUBLE_EQ(vResult.dY, 8.0);
    EXPECT_DOUBLE_EQ(vResult.dZ, 9.0);
}


TEST(StableNormalizationTests, RejectNonFinite)
{
    const double dNaN =
        std::numeric_limits<double>::quiet_NaN();

    const double dInfinity =
        std::numeric_limits<double>::infinity();

    const SVector3 vValues[]{
        {dNaN, 1.0, 0.0},
        {0.0, dNaN, 1.0},
        {0.0, 1.0, dNaN},
        {dInfinity, 0.0, 1.0},
        {0.0, -dInfinity, 1.0},
        {1.0, 0.0, dInfinity}
    };

    for (const SVector3& vValue : vValues)
    {
        SVector3 vResult{ 7.0, 8.0, 9.0 };

        EXPECT_FALSE(
            tryNormalize(vValue, vResult));

        EXPECT_DOUBLE_EQ(vResult.dX, 7.0);
        EXPECT_DOUBLE_EQ(vResult.dY, 8.0);
        EXPECT_DOUBLE_EQ(vResult.dZ, 9.0);
    }
}


TEST(StableNormalizationTests, InPlaceNormalization)
{
    SVector3 vValue{
        -3e200,
        4e200,
        0.0
    };

    ASSERT_TRUE(
        tryNormalize(vValue, vValue));

    EXPECT_NEAR(vValue.dX, -0.6, 1e-14);
    EXPECT_NEAR(vValue.dY, 0.8, 1e-14);
    EXPECT_NEAR(vValue.dZ, 0.0, 1e-14);
}


TEST(FloatingPointTests, LargeWorldCoordinates)
{
    const double dA = 100'000'000.0;
    const double dB = 100'000'001.0;

    const float fA = static_cast<float>(dA);
    const float fB = static_cast<float>(dB);

    EXPECT_FLOAT_EQ(fB - fA, 0.0f);

    EXPECT_DOUBLE_EQ(dB - dA, 1.0);

    EXPECT_FLOAT_EQ(
        static_cast<float>(dB - dA),
        1.0f);
}