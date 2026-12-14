#include "fortrend/math/norms.h"

#include <gtest/gtest.h>

#include <cmath>

using namespace fortrend::math;


TEST(VectorNormTests, KnownValues)
{
    const SVector3 vValue{ 3.0, -4.0, 12.0 };

    EXPECT_DOUBLE_EQ(normL1(vValue), 19.0);
    EXPECT_NEAR(length(vValue), 13.0, 1e-12);
    EXPECT_DOUBLE_EQ(normLInf(vValue), 12.0);
}


TEST(VectorNormTests, ZeroVector)
{
    const SVector3 vValue{};

    EXPECT_DOUBLE_EQ(normL1(vValue), 0.0);
    EXPECT_DOUBLE_EQ(length(vValue), 0.0);
    EXPECT_DOUBLE_EQ(normLInf(vValue), 0.0);
}


TEST(VectorNormTests, AbsoluteHomogeneity)
{
    const SVector3 vValue{ 3.0, -4.0, 12.0 };

    constexpr double dScale = -2.0;

    const SVector3 vScaled =
        vValue * dScale;

    EXPECT_DOUBLE_EQ(
        normL1(vScaled),
        std::abs(dScale) * normL1(vValue));

    EXPECT_NEAR(
        length(vScaled),
        std::abs(dScale) * length(vValue),
        1e-12);

    EXPECT_DOUBLE_EQ(
        normLInf(vScaled),
        std::abs(dScale) * normLInf(vValue));
}


TEST(VectorNormTests, TriangleInequality)
{
    const SVector3 vA{ 3.0, 4.0, 0.0 };
    const SVector3 vB{ -2.0, 1.0, 5.0 };

    const SVector3 vSum = vA + vB;

    EXPECT_LE(
        normL1(vSum),
        normL1(vA) + normL1(vB));

    EXPECT_LE(
        length(vSum),
        length(vA) + length(vB) + 1e-12);

    EXPECT_LE(
        normLInf(vSum),
        normLInf(vA) + normLInf(vB));
}


TEST(VectorNormTests, NormBounds)
{
    const SVector3 vValues[]{
        {0.0, 0.0, 0.0},
        {1.0, 0.0, 0.0},
        {3.0, -4.0, 12.0},
        {1.0, 1.0, 1.0},
        {-5.0, 2.0, 3.0}
    };

    constexpr double dTolerance = 1e-12;

    for (const SVector3& vValue : vValues)
    {
        const double dL1 = normL1(vValue);
        const double dL2 = length(vValue);
        const double dLInf = normLInf(vValue);

        EXPECT_LE(dLInf, dL2 + dTolerance);
        EXPECT_LE(dL2, dL1 + dTolerance);

        EXPECT_LE(
            dL1,
            std::sqrt(3.0) * dL2 + dTolerance);

        EXPECT_LE(
            dL2,
            std::sqrt(3.0) * dLInf + dTolerance);

        EXPECT_LE(
            dL1,
            3.0 * dLInf + dTolerance);
    }
}


TEST(DistanceMetricTests, KnownDistances)
{
    const SPoint3 ptA{ 1.0, 2.0, 3.0 };
    const SPoint3 ptB{ 4.0, -2.0, 15.0 };

    EXPECT_DOUBLE_EQ(
        distanceL1(ptA, ptB),
        19.0);

    EXPECT_DOUBLE_EQ(
        distanceLInf(ptA, ptB),
        12.0);
}


TEST(DistanceMetricTests, SymmetryAndIdentity)
{
    const SPoint3 ptA{ 1.0, 2.0, 3.0 };
    const SPoint3 ptB{ 4.0, -2.0, 15.0 };

    EXPECT_DOUBLE_EQ(
        distanceL1(ptA, ptB),
        distanceL1(ptB, ptA));

    EXPECT_DOUBLE_EQ(
        distanceLInf(ptA, ptB),
        distanceLInf(ptB, ptA));

    EXPECT_DOUBLE_EQ(
        distanceL1(ptA, ptA),
        0.0);

    EXPECT_DOUBLE_EQ(
        distanceLInf(ptA, ptA),
        0.0);

    EXPECT_GT(distanceL1(ptA, ptB), 0.0);
    EXPECT_GT(distanceLInf(ptA, ptB), 0.0);
}


TEST(DistanceMetricTests, TranslationInvariance)
{
    const SPoint3 ptA{ 1.0, 2.0, 3.0 };
    const SPoint3 ptB{ 4.0, -2.0, 15.0 };

    const SVector3 vOffset{ 10.0, -20.0, 30.0 };

    EXPECT_DOUBLE_EQ(
        distanceL1(ptA, ptB),
        distanceL1(
            ptA + vOffset,
            ptB + vOffset));

    EXPECT_DOUBLE_EQ(
        distanceLInf(ptA, ptB),
        distanceLInf(
            ptA + vOffset,
            ptB + vOffset));
}


TEST(VectorNormTests, CauchySchwarzInequality)
{
    const SVector3 vValues[]{
        {0.0, 0.0, 0.0},
        {1.0, 0.0, 0.0},
        {-1.0, 0.0, 0.0},
        {0.0, 1.0, 0.0},
        {3.0, 4.0, 0.0},
        {1.0, 2.0, 2.0}
    };

    for (const SVector3& vA : vValues)
    {
        for (const SVector3& vB : vValues)
        {
            EXPECT_LE(
                std::abs(dot(vA, vB)),
                length(vA) * length(vB) + 1e-12);
        }
    }
}


TEST(DistanceMetricTests, SquaredDistanceIsNotMetric)
{
    const SPoint3 ptA{ 0.0, 0.0, 0.0 };
    const SPoint3 ptB{ 1.0, 0.0, 0.0 };
    const SPoint3 ptC{ 2.0, 0.0, 0.0 };

    const SVector3 vAB = ptB - ptA;
    const SVector3 vBC = ptC - ptB;
    const SVector3 vAC = ptC - ptA;

    const double dAB = dot(vAB, vAB);
    const double dBC = dot(vBC, vBC);
    const double dAC = dot(vAC, vAC);

    EXPECT_GT(dAC, dAB + dBC);
}