#include "fortrend/math/affine.h"

#include <gtest/gtest.h>

#include <limits>

using namespace fortrend::math;


// ==================================================
// Compile-time checks
// ==================================================

template<typename T>
concept CanAddToItself = requires(const T & tValue)
{
    tValue + tValue;
};

static_assert(CanAddToItself<SVector3>);
static_assert(!CanAddToItself<SPoint3>);


// ==================================================
// Linear interpolation
// ==================================================

TEST(LerpTests, Endpoints)
{
    const SPoint3 ptA{ 0.0, 0.0, 2.0 };
    const SPoint3 ptB{ 4.0, 0.0, 2.0 };

    const SPoint3 ptStart = lerp(ptA, ptB, 0.0);
    const SPoint3 ptEnd = lerp(ptA, ptB, 1.0);

    EXPECT_DOUBLE_EQ(ptStart.dX, ptA.dX);
    EXPECT_DOUBLE_EQ(ptStart.dY, ptA.dY);
    EXPECT_DOUBLE_EQ(ptStart.dZ, ptA.dZ);

    EXPECT_DOUBLE_EQ(ptEnd.dX, ptB.dX);
    EXPECT_DOUBLE_EQ(ptEnd.dY, ptB.dY);
    EXPECT_DOUBLE_EQ(ptEnd.dZ, ptB.dZ);
}

TEST(LerpTests, QuarterPoint)
{
    const SPoint3 ptA{ 2.0, 1.0, 0.0 };
    const SPoint3 ptB{ 10.0, 5.0, 0.0 };

    const SPoint3 ptResult = lerp(ptA, ptB, 0.25);

    EXPECT_DOUBLE_EQ(ptResult.dX, 4.0);
    EXPECT_DOUBLE_EQ(ptResult.dY, 2.0);
    EXPECT_DOUBLE_EQ(ptResult.dZ, 0.0);
}


TEST(LerpTests, Extrapolation)
{
    const SPoint3 ptA{ 0.0, 0.0, 0.0 };
    const SPoint3 ptB{ 4.0, 0.0, 0.0 };

    const SPoint3 ptBefore = lerp(ptA, ptB, -0.5);

    const SPoint3 ptAfter =         lerp(ptA, ptB, 1.5);

    EXPECT_DOUBLE_EQ(ptBefore.dX, -2.0);
    EXPECT_DOUBLE_EQ(ptAfter.dX, 6.0);
}


TEST(LerpTests, VectorInterpolation)
{
    const SVector3 vA{ 1.0, 2.0, 3.0 };
    const SVector3 vB{ 3.0, 4.0, 5.0 };

    const SVector3 vResult = lerp(vA, vB, 0.5);

    EXPECT_DOUBLE_EQ(vResult.dX, 2.0);
    EXPECT_DOUBLE_EQ(vResult.dY, 3.0);
    EXPECT_DOUBLE_EQ(vResult.dZ, 4.0);
}


TEST(LerpTests, TranslationEquivariance)
{
    const SPoint3 ptA{ 2.0, 1.0, 0.0 };
    const SPoint3 ptB{ 10.0, 5.0, 0.0 };

    const SVector3 vOffset{ 10.0, -20.0, 30.0 };

    const SPoint3 ptExpected = lerp(ptA, ptB, 0.25) + vOffset;

    const SPoint3 ptResult = lerp( ptA + vOffset, ptB + vOffset, 0.25); 
    EXPECT_NEAR(
        ptResult.dX,
        ptExpected.dX,
        1e-12);

    EXPECT_NEAR(
        ptResult.dY,
        ptExpected.dY,
        1e-12);

    EXPECT_NEAR(
        ptResult.dZ,
        ptExpected.dZ,
        1e-12);
}


TEST(LerpTests, ExtremeOppositeCoordinates)
{
    const double dMax =
        std::numeric_limits<double>::max();

    const SPoint3 ptA{ -dMax, 0.0, 0.0 };
    const SPoint3 ptB{ dMax, 0.0, 0.0 };

    const SPoint3 ptResult =
        lerp(ptA, ptB, 0.5);

    EXPECT_DOUBLE_EQ(ptResult.dX, 0.0);
    EXPECT_DOUBLE_EQ(ptResult.dY, 0.0);
    EXPECT_DOUBLE_EQ(ptResult.dZ, 0.0);
}


TEST(LerpTests, IdenticalPoints)
{
    const SPoint3 ptA{ 2.0, 3.0, 4.0 };

    const SPoint3 ptResult =
        lerp(ptA, ptA, 0.75);

    EXPECT_DOUBLE_EQ(ptResult.dX, 2.0);
    EXPECT_DOUBLE_EQ(ptResult.dY, 3.0);
    EXPECT_DOUBLE_EQ(ptResult.dZ, 4.0);
}


// ==================================================
// Triangle affine combinations
// ==================================================

TEST(TriangleAffineTests, Vertices)
{
    const SPoint3 ptA{ 0.0, 0.0, 2.0 };
    const SPoint3 ptB{ 4.0, 0.0, 2.0 };
    const SPoint3 ptC{ 0.0, 4.0, 2.0 };

    const SPoint3 ptResultA =
        trianglePoint(
            ptA, ptB, ptC, 0.0, 0.0);

    const SPoint3 ptResultB =
        trianglePoint(
            ptA, ptB, ptC, 1.0, 0.0);

    const SPoint3 ptResultC =
        trianglePoint(
            ptA, ptB, ptC, 0.0, 1.0);

    EXPECT_DOUBLE_EQ(ptResultA.dX, ptA.dX);
    EXPECT_DOUBLE_EQ(ptResultA.dY, ptA.dY);
    EXPECT_DOUBLE_EQ(ptResultA.dZ, ptA.dZ);

    EXPECT_DOUBLE_EQ(ptResultB.dX, ptB.dX);
    EXPECT_DOUBLE_EQ(ptResultB.dY, ptB.dY);
    EXPECT_DOUBLE_EQ(ptResultB.dZ, ptB.dZ);

    EXPECT_DOUBLE_EQ(ptResultC.dX, ptC.dX);
    EXPECT_DOUBLE_EQ(ptResultC.dY, ptC.dY);
    EXPECT_DOUBLE_EQ(ptResultC.dZ, ptC.dZ);
}


TEST(TriangleAffineTests, InteriorPoint)
{
    const SPoint3 ptA{ 0.0, 0.0, 2.0 };
    const SPoint3 ptB{ 4.0, 0.0, 2.0 };
    const SPoint3 ptC{ 0.0, 4.0, 2.0 };

    const SPoint3 ptResult = trianglePoint(ptA, ptB, ptC, 0.25, 0.5);

    EXPECT_DOUBLE_EQ(ptResult.dX, 1.0);
    EXPECT_DOUBLE_EQ(ptResult.dY, 2.0);
    EXPECT_DOUBLE_EQ(ptResult.dZ, 2.0);
}


TEST(TriangleAffineTests, ExteriorPoint)
{
    const SPoint3 ptA{ 0.0, 0.0, 2.0 };
    const SPoint3 ptB{ 4.0, 0.0, 2.0 };
    const SPoint3 ptC{ 0.0, 4.0, 2.0 };

    const SPoint3 ptResult = trianglePoint(ptA, ptB, ptC, 0.75, 0.75);

    EXPECT_DOUBLE_EQ(ptResult.dX, 3.0);
    EXPECT_DOUBLE_EQ(ptResult.dY, 3.0);
    EXPECT_DOUBLE_EQ(ptResult.dZ, 2.0);

    EXPECT_FALSE(isConvexTriangleWeights(0.75, 0.75));
}

TEST(TriangleAffineTests, TranslationEquivariance)
{
    const SPoint3 ptA{ 0.0, 0.0, 2.0 };
    const SPoint3 ptB{ 4.0, 0.0, 2.0 };
    const SPoint3 ptC{ 0.0, 4.0, 2.0 };

    const SVector3 vOffset{ 10.0, -20.0, 30.0 };

    const SPoint3 ptExpected =
        trianglePoint(ptA, ptB, ptC, 0.25, 0.5) + vOffset;

    const SPoint3 ptResult =
        trianglePoint( ptA + vOffset, ptB + vOffset, ptC + vOffset, 0.25, 0.5);

    EXPECT_NEAR( ptResult.dX, ptExpected.dX, 1e-12);

    EXPECT_NEAR( ptResult.dY, ptExpected.dY, 1e-12);

    EXPECT_NEAR( ptResult.dZ, ptExpected.dZ, 1e-12);
}


// ==================================================
// Convex combination validation
// ==================================================

TEST(ConvexWeightsTests, ValidWeights)
{
    EXPECT_TRUE(isConvexTriangleWeights(0.0, 0.0));

    EXPECT_TRUE(isConvexTriangleWeights(1.0, 0.0));

    EXPECT_TRUE(isConvexTriangleWeights(0.0, 1.0));

    EXPECT_TRUE(isConvexTriangleWeights(0.25, 0.5));

    EXPECT_TRUE(isConvexTriangleWeights(0.5, 0.5));
}


TEST(ConvexWeightsTests, InvalidWeights)
{
    EXPECT_FALSE(isConvexTriangleWeights(-0.1, 0.5));

    EXPECT_FALSE(isConvexTriangleWeights(0.5, -0.1));

    EXPECT_FALSE(isConvexTriangleWeights(0.75, 0.75));

    const double dNaN = std::numeric_limits<double>::quiet_NaN();

    const double dInfinity = std::numeric_limits<double>::infinity();

    EXPECT_FALSE(isConvexTriangleWeights(dNaN, 0.0));

    EXPECT_FALSE(isConvexTriangleWeights(0.0, dNaN));

    EXPECT_FALSE(isConvexTriangleWeights(dInfinity, 0.0));
}