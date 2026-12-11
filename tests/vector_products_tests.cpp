#include "fortrend/math/geometry.h"

#include <gtest/gtest.h>

#include <cmath>
#include <limits>
#include <type_traits>
#include <numbers>

using fortrend::math::SPoint3;
using fortrend::math::SVector3;
using fortrend::math::length;
using fortrend::math::lengthSquared;
using fortrend::math::distance;
using fortrend::math::distanceSquared;
using fortrend::math::tryNormalize;
using fortrend::math::almostEqual;
using fortrend::math::dot;
using fortrend::math::tryAngleBetween;
using fortrend::math::tryProject;
using fortrend::math::tryReject;


// ==================================================
// Cross product — Lesson 4
// ==================================================

TEST(CrossProductTests, CoordinateAxes)
{
    const SVector3 vX{ 1.0, 0.0, 0.0 };
    const SVector3 vY{ 0.0, 1.0, 0.0 };
    const SVector3 vZ{ 0.0, 0.0, 1.0 };

    const SVector3 vXY = cross(vX, vY);
    const SVector3 vYZ = cross(vY, vZ);
    const SVector3 vZX = cross(vZ, vX);

    EXPECT_DOUBLE_EQ(vXY.dX, 0.0);
    EXPECT_DOUBLE_EQ(vXY.dY, 0.0);
    EXPECT_DOUBLE_EQ(vXY.dZ, 1.0);

    EXPECT_DOUBLE_EQ(vYZ.dX, 1.0);
    EXPECT_DOUBLE_EQ(vYZ.dY, 0.0);
    EXPECT_DOUBLE_EQ(vYZ.dZ, 0.0);

    EXPECT_DOUBLE_EQ(vZX.dX, 0.0);
    EXPECT_DOUBLE_EQ(vZX.dY, 1.0);
    EXPECT_DOUBLE_EQ(vZX.dZ, 0.0);
}

TEST(CrossProductTests, OrdinaryAndOrthogonal)
{
    const SVector3 vA{ 1.0, 2.0, 3.0 };
    const SVector3 vB{ 4.0, 5.0, 6.0 };

    const SVector3 vResult = cross(vA, vB);

    EXPECT_DOUBLE_EQ(vResult.dX, -3.0);
    EXPECT_DOUBLE_EQ(vResult.dY, 6.0);
    EXPECT_DOUBLE_EQ(vResult.dZ, -3.0);

    EXPECT_DOUBLE_EQ(dot(vA, vResult), 0.0);
    EXPECT_DOUBLE_EQ(dot(vB, vResult), 0.0);
}

TEST(CrossProductTests, Anticommutativity)
{
    const SVector3 vA{ 1.0, 2.0, 3.0 };
    const SVector3 vB{ 4.0, 5.0, 6.0 };

    const SVector3 vAB = cross(vA, vB);
    const SVector3 vBA = cross(vB, vA);

    EXPECT_DOUBLE_EQ(vAB.dX, -vBA.dX);
    EXPECT_DOUBLE_EQ(vAB.dY, -vBA.dY);
    EXPECT_DOUBLE_EQ(vAB.dZ, -vBA.dZ);
}

TEST(CrossProductTests, CollinearAndZero)
{
    const SVector3 vA{ 1.0, 2.0, 3.0 };

    EXPECT_DOUBLE_EQ(lengthSquared(cross(vA, 2.0 * vA)), 0.0);

    EXPECT_DOUBLE_EQ(lengthSquared(cross(vA, -vA)), 0.0);

    EXPECT_DOUBLE_EQ(lengthSquared(cross(vA, SVector3{})), 0.0);
}

TEST(CrossProductTests, LagrangeIdentity)
{
    const SVector3 vA{ 1.0, 2.0, 3.0 };
    const SVector3 vB{ 4.0, 5.0, 6.0 };

    const double dDot = dot(vA, vB);

    const double dExpected = lengthSquared(vA) * lengthSquared(vB) - dDot * dDot;

    EXPECT_DOUBLE_EQ(lengthSquared(cross(vA, vB)), dExpected);
}

// ==================================================
// Scalar triple product
// ==================================================

TEST(ScalarTripleProductTests, SignedVolume)
{
    const SVector3 vA{ 2.0, 0.0, 0.0 };
    const SVector3 vB{ 0.0, 3.0, 0.0 };
    const SVector3 vC{ 1.0, 1.0, 4.0 };

    EXPECT_DOUBLE_EQ(scalarTripleProduct(vA, vB, vC), 24.0);

    EXPECT_DOUBLE_EQ(scalarTripleProduct(vB, vA, vC), -24.0);
}

TEST(ScalarTripleProductTests, CyclicPermutation)
{
    const SVector3 vA{ 2.0, 0.0, 0.0 };
    const SVector3 vB{ 0.0, 3.0, 0.0 };
    const SVector3 vC{ 1.0, 1.0, 4.0 };

    const double dVolume = scalarTripleProduct(vA, vB, vC);

    EXPECT_DOUBLE_EQ(scalarTripleProduct(vB, vC, vA), dVolume);

    EXPECT_DOUBLE_EQ(scalarTripleProduct(vC, vA, vB), dVolume);
}

TEST(ScalarTripleProductTests, Coplanar)
{
    const SVector3 vA{ 1.0, 0.0, 0.0 };
    const SVector3 vB{ 0.0, 1.0, 0.0 };
    const SVector3 vC{ 3.0, 4.0, 0.0 };

    EXPECT_DOUBLE_EQ(scalarTripleProduct(vA, vB, vC), 0.0);
}

// ==================================================
// Triangle operations
// ==================================================

TEST(TriangleTests, AreaAndNormal)
{
    const SPoint3 ptA{ 1.0, 1.0, 2.0 };
    const SPoint3 ptB{ 4.0, 1.0, 2.0 };
    const SPoint3 ptC{ 1.0, 5.0, 2.0 };

    EXPECT_DOUBLE_EQ(triangleArea(ptA, ptB, ptC), 6.0);

    SVector3 vNormal{};

    ASSERT_TRUE(tryTriangleUnitNormal(ptA, ptB, ptC, vNormal));

    EXPECT_DOUBLE_EQ(vNormal.dX, 0.0);
    EXPECT_DOUBLE_EQ(vNormal.dY, 0.0);
    EXPECT_DOUBLE_EQ(vNormal.dZ, 1.0);

    EXPECT_NEAR(length(vNormal), 1.0, 1e-14);

    EXPECT_NEAR(dot(vNormal, ptB - ptA), 0.0, 1e-14);

    EXPECT_NEAR(dot(vNormal, ptC - ptA), 0.0, 1e-14);
}

TEST(TriangleTests, ReverseWinding)
{
    const SPoint3 ptA{ 1.0, 1.0, 2.0 };
    const SPoint3 ptB{ 4.0, 1.0, 2.0 };
    const SPoint3 ptC{ 1.0, 5.0, 2.0 };

    SVector3 vNormalABC{};
    SVector3 vNormalACB{};

    ASSERT_TRUE(
        tryTriangleUnitNormal(
            ptA, ptB, ptC, vNormalABC));

    ASSERT_TRUE(
        tryTriangleUnitNormal(
            ptA, ptC, ptB, vNormalACB));

    EXPECT_DOUBLE_EQ(
        vNormalABC.dX,
        -vNormalACB.dX);

    EXPECT_DOUBLE_EQ(
        vNormalABC.dY,
        -vNormalACB.dY);

    EXPECT_DOUBLE_EQ(
        vNormalABC.dZ,
        -vNormalACB.dZ);

    EXPECT_DOUBLE_EQ(
        triangleArea(ptA, ptB, ptC),
        triangleArea(ptA, ptC, ptB));
}

TEST(TriangleTests, Degenerate)
{
    const SPoint3 ptA{ 0.0, 0.0, 0.0 };
    const SPoint3 ptB{ 1.0, 1.0, 0.0 };
    const SPoint3 ptC{ 2.0, 2.0, 0.0 };

    EXPECT_DOUBLE_EQ(
        triangleArea(ptA, ptB, ptC),
        0.0);

    SVector3 vNormal{ 7.0, 8.0, 9.0 };

    EXPECT_FALSE(
        tryTriangleUnitNormal(
            ptA, ptB, ptC, vNormal));

    EXPECT_FALSE(
        tryTriangleUnitNormal(
            ptA, ptA, ptC, vNormal));

    EXPECT_DOUBLE_EQ(vNormal.dX, 7.0);
    EXPECT_DOUBLE_EQ(vNormal.dY, 8.0);
    EXPECT_DOUBLE_EQ(vNormal.dZ, 9.0);
}

TEST(TriangleTests, TranslationInvariant)
{
    const SPoint3 ptA{ 1.0, 1.0, 2.0 };
    const SPoint3 ptB{ 4.0, 1.0, 2.0 };
    const SPoint3 ptC{ 1.0, 5.0, 2.0 };

    const SVector3 vOffset{ 10.0, -20.0, 30.0 };

    EXPECT_DOUBLE_EQ(
        triangleArea(ptA, ptB, ptC),
        triangleArea(
            ptA + vOffset,
            ptB + vOffset,
            ptC + vOffset));

    SVector3 vNormal{};

    ASSERT_TRUE(
        tryTriangleUnitNormal(
            ptA + vOffset,
            ptB + vOffset,
            ptC + vOffset,
            vNormal));

    EXPECT_DOUBLE_EQ(vNormal.dX, 0.0);
    EXPECT_DOUBLE_EQ(vNormal.dY, 0.0);
    EXPECT_DOUBLE_EQ(vNormal.dZ, 1.0);
}

TEST(TriangleTests, ExtremeEdgeLengths)
{
    const SPoint3 ptA{};

    const SPoint3 ptLargeB{ 1e200, 0.0, 0.0 };
    const SPoint3 ptLargeC{ 0.0, 1e200, 0.0 };

    const SPoint3 ptSmallB{ 1e-200, 0.0, 0.0 };
    const SPoint3 ptSmallC{ 0.0, 1e-200, 0.0 };

    SVector3 vNormal{};

    ASSERT_TRUE(
        tryTriangleUnitNormal(
            ptA,
            ptLargeB,
            ptLargeC,
            vNormal));

    EXPECT_DOUBLE_EQ(vNormal.dX, 0.0);
    EXPECT_DOUBLE_EQ(vNormal.dY, 0.0);
    EXPECT_DOUBLE_EQ(vNormal.dZ, 1.0);

    ASSERT_TRUE(
        tryTriangleUnitNormal(
            ptA,
            ptSmallB,
            ptSmallC,
            vNormal));

    EXPECT_DOUBLE_EQ(vNormal.dX, 0.0);
    EXPECT_DOUBLE_EQ(vNormal.dY, 0.0);
    EXPECT_DOUBLE_EQ(vNormal.dZ, 1.0);
}

TEST(TriangleTests, NonFiniteAndOverflow)
{
    const double dNaN =
        std::numeric_limits<double>::quiet_NaN();

    const double dInfinity =
        std::numeric_limits<double>::infinity();

    const double dMax =
        std::numeric_limits<double>::max();

    const SPoint3 ptA{};
    const SPoint3 ptC{ 0.0, 1.0, 0.0 };

    const SPoint3 ptNaN{ dNaN, 0.0, 0.0 };
    const SPoint3 ptInfinity{ dInfinity, 0.0, 0.0 };

    SVector3 vNormal{ 7.0, 8.0, 9.0 };

    EXPECT_FALSE(
        tryTriangleUnitNormal(
            ptA, ptNaN, ptC, vNormal));

    EXPECT_FALSE(
        tryTriangleUnitNormal(
            ptA, ptInfinity, ptC, vNormal));

    EXPECT_FALSE(
        tryTriangleUnitNormal(
            SPoint3{ -dMax, 0.0, 0.0 },
            SPoint3{ dMax, 0.0, 0.0 },
            ptC,
            vNormal));

    EXPECT_DOUBLE_EQ(vNormal.dX, 7.0);
    EXPECT_DOUBLE_EQ(vNormal.dY, 8.0);
    EXPECT_DOUBLE_EQ(vNormal.dZ, 9.0);
}