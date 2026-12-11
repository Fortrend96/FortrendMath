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
// Vector operations Ч Lesson 1
// ==================================================

TEST(Vector3Tests, DefaultVectorIsZero)
{
    const SVector3 vValue{};

    EXPECT_DOUBLE_EQ(vValue.dX, 0.0);
    EXPECT_DOUBLE_EQ(vValue.dY, 0.0);
    EXPECT_DOUBLE_EQ(vValue.dZ, 0.0);
}

TEST(Vector3Tests, Addition)
{
    const SVector3 vA{ 1.0, 2.0, 3.0 };
    const SVector3 vB{ 4.0, 5.0, 6.0 };

    const SVector3 vResult = vA + vB;

    EXPECT_DOUBLE_EQ(vResult.dX, 5.0);
    EXPECT_DOUBLE_EQ(vResult.dY, 7.0);
    EXPECT_DOUBLE_EQ(vResult.dZ, 9.0);
}

TEST(Vector3Tests, Subtraction)
{
    const SVector3 vA{ 4.0, 5.0, 6.0 };
    const SVector3 vB{ 1.0, 2.0, 3.0 };

    const SVector3 vResult = vA - vB;

    EXPECT_DOUBLE_EQ(vResult.dX, 3.0);
    EXPECT_DOUBLE_EQ(vResult.dY, 3.0);
    EXPECT_DOUBLE_EQ(vResult.dZ, 3.0);
}

TEST(Vector3Tests, Negation)
{
    const SVector3 vValue{ 1.0, -2.0, 3.0 };

    const SVector3 vResult = -vValue;

    EXPECT_DOUBLE_EQ(vResult.dX, -1.0);
    EXPECT_DOUBLE_EQ(vResult.dY, 2.0);
    EXPECT_DOUBLE_EQ(vResult.dZ, -3.0);
}

TEST(Vector3Tests, ScalarMultiplication)
{
    const SVector3 vValue{ 1.0, 2.0, 3.0 };

    const SVector3 vResult = vValue * 2.0;
    const SVector3 vReverse = 2.0 * vValue;

    EXPECT_DOUBLE_EQ(vResult.dX, 2.0);
    EXPECT_DOUBLE_EQ(vResult.dY, 4.0);
    EXPECT_DOUBLE_EQ(vResult.dZ, 6.0);

    EXPECT_DOUBLE_EQ(vReverse.dX, vResult.dX);
    EXPECT_DOUBLE_EQ(vReverse.dY, vResult.dY);
    EXPECT_DOUBLE_EQ(vReverse.dZ, vResult.dZ);
}

TEST(Vector3Tests, MultiplicationByZero)
{
    const SVector3 vValue{ 1.0, 2.0, 3.0 };

    const SVector3 vResult = vValue * 0.0;

    EXPECT_DOUBLE_EQ(vResult.dX, 0.0);
    EXPECT_DOUBLE_EQ(vResult.dY, 0.0);
    EXPECT_DOUBLE_EQ(vResult.dZ, 0.0);
}

// ==================================================
// Point operations Ч Lesson 1
// ==================================================

TEST(Point3Tests, DifferenceProducesVector)
{
    const SPoint3 ptA{ 10.0, 5.0, 2.0 };
    const SPoint3 ptB{ 13.0, 9.0, 2.0 };

    const SVector3 vResult = ptB - ptA;

    EXPECT_DOUBLE_EQ(vResult.dX, 3.0);
    EXPECT_DOUBLE_EQ(vResult.dY, 4.0);
    EXPECT_DOUBLE_EQ(vResult.dZ, 0.0);
}

TEST(Point3Tests, TranslationByVector)
{
    const SPoint3 ptValue{ 10.0, 5.0, 2.0 };
    const SVector3 vOffset{ 3.0, 4.0, 0.0 };

    const SPoint3 ptResult = ptValue + vOffset;

    EXPECT_DOUBLE_EQ(ptResult.dX, 13.0);
    EXPECT_DOUBLE_EQ(ptResult.dY, 9.0);
    EXPECT_DOUBLE_EQ(ptResult.dZ, 2.0);
}

TEST(Point3Tests, SubtractVector)
{
    const SPoint3 ptValue{ 13.0, 9.0, 2.0 };
    const SVector3 vOffset{ 3.0, 4.0, 0.0 };

    const SPoint3 ptResult = ptValue - vOffset;

    EXPECT_DOUBLE_EQ(ptResult.dX, 10.0);
    EXPECT_DOUBLE_EQ(ptResult.dY, 5.0);
    EXPECT_DOUBLE_EQ(ptResult.dZ, 2.0);
}

TEST(Point3Tests, DifferenceOfIdenticalPointsIsZero)
{
    const SPoint3 ptValue{ 10.0, 5.0, 2.0 };

    const SVector3 vResult = ptValue - ptValue;

    EXPECT_DOUBLE_EQ(vResult.dX, 0.0);
    EXPECT_DOUBLE_EQ(vResult.dY, 0.0);
    EXPECT_DOUBLE_EQ(vResult.dZ, 0.0);
}

TEST(Point3Tests, DifferenceIsTranslationInvariant)
{
    const SPoint3 ptA{ 10.0, 5.0, 2.0 };
    const SPoint3 ptB{ 13.0, 9.0, 2.0 };
    const SVector3 vOffset{ 100.0, -50.0, 12.0 };

    const SVector3 vOriginal = ptB - ptA;

    const SVector3 vTranslated =
        (ptB + vOffset) - (ptA + vOffset);

    EXPECT_DOUBLE_EQ(vTranslated.dX, vOriginal.dX);
    EXPECT_DOUBLE_EQ(vTranslated.dY, vOriginal.dY);
    EXPECT_DOUBLE_EQ(vTranslated.dZ, vOriginal.dZ);
}

TEST(Point3Tests, Midpoint)
{
    const SPoint3 ptA{ 10.0, 5.0, 2.0 };
    const SPoint3 ptB{ 13.0, 9.0, 2.0 };

    const SPoint3 ptMiddle =
        ptA + 0.5 * (ptB - ptA);

    EXPECT_DOUBLE_EQ(ptMiddle.dX, 11.5);
    EXPECT_DOUBLE_EQ(ptMiddle.dY, 7.0);
    EXPECT_DOUBLE_EQ(ptMiddle.dZ, 2.0);
}

// ==================================================
// Length Ч Lesson 2
// ==================================================

TEST(LengthTests, LengthAndSquaredLength)
{
    const SVector3 vA{ 3.0, 4.0, 0.0 };
    const SVector3 vB{ 2.0, 3.0, 6.0 };

    EXPECT_DOUBLE_EQ(length(vA), 5.0);
    EXPECT_DOUBLE_EQ(lengthSquared(vA), 25.0);

    EXPECT_DOUBLE_EQ(length(vB), 7.0);
    EXPECT_DOUBLE_EQ(lengthSquared(vB), 49.0);
}

TEST(LengthTests, ZeroAndOppositeVector)
{
    const SVector3 vZero{};
    const SVector3 vValue{ 3.0, 4.0, 0.0 };

    EXPECT_DOUBLE_EQ(length(vZero), 0.0);
    EXPECT_DOUBLE_EQ(lengthSquared(vZero), 0.0);

    EXPECT_DOUBLE_EQ(length(-vValue), length(vValue));
}

TEST(LengthTests, ExtremeRange)
{
    const SVector3 vLarge{ 1e200, 1e200, 0.0 };
    const SVector3 vSmall{ 1e-200, 1e-200, 0.0 };

    EXPECT_TRUE(std::isfinite(length(vLarge)));

    EXPECT_NEAR(length(vLarge) / 1e200, std::sqrt(2.0), 1e-14);

    EXPECT_GT(length(vSmall), 0.0);

    EXPECT_NEAR(length(vSmall) / 1e-200, std::sqrt(2.0), 1e-14);

    // ѕровер€ем ограничени€ квадрата длины.
    EXPECT_TRUE(std::isinf(lengthSquared(vLarge)));
    EXPECT_DOUBLE_EQ(lengthSquared(vSmall), 0.0);
}

// ==================================================
// Distance Ч Lesson 2
// ==================================================

TEST(DistanceTests, DistanceAndSquaredDistance)
{
    const SPoint3 ptA{ 10.0, 5.0, 2.0 };
    const SPoint3 ptB{ 13.0, 9.0, 2.0 };

    EXPECT_DOUBLE_EQ(distance(ptA, ptB), 5.0);
    EXPECT_DOUBLE_EQ(distanceSquared(ptA, ptB), 25.0);
}

TEST(DistanceTests, SymmetryAndIdenticalPoints)
{
    const SPoint3 ptA{ 1.0, 2.0, 3.0 };
    const SPoint3 ptB{ 4.0, 6.0, 3.0 };

    EXPECT_DOUBLE_EQ(distance(ptA, ptB), distance(ptB, ptA));

    EXPECT_DOUBLE_EQ(distance(ptA, ptA), 0.0);
}

TEST(DistanceTests, TranslationInvariant)
{
    const SPoint3 ptA{ 10.0, 5.0, 2.0 };
    const SPoint3 ptB{ 13.0, 9.0, 2.0 };

    const SVector3 vOffset{ 100.0, -50.0, 12.0 };

    EXPECT_DOUBLE_EQ(distance(ptA, ptB), distance(ptA + vOffset, ptB + vOffset));
}

// ==================================================
// Normalization Ч Lesson 2
// ==================================================

TEST(NormalizationTests, OrdinaryVector)
{
    const SVector3 vValue{ 3.0, 4.0, 0.0 };

    SVector3 vResult{};

    ASSERT_TRUE(tryNormalize(vValue, vResult));

    EXPECT_NEAR(vResult.dX, 0.6, 1e-14);
    EXPECT_NEAR(vResult.dY, 0.8, 1e-14);
    EXPECT_DOUBLE_EQ(vResult.dZ, 0.0);

    EXPECT_NEAR(length(vResult), 1.0, 1e-14);
}

TEST(NormalizationTests, UnitAndNegativeVector)
{
    const SVector3 vUnit{ 1.0, 0.0, 0.0 };
    const SVector3 vNegative{ -3.0, -4.0, 0.0 };

    SVector3 vResult{};

    ASSERT_TRUE(tryNormalize(vUnit, vResult));

    EXPECT_DOUBLE_EQ(vResult.dX, 1.0);
    EXPECT_DOUBLE_EQ(vResult.dY, 0.0);
    EXPECT_DOUBLE_EQ(vResult.dZ, 0.0);

    ASSERT_TRUE(tryNormalize(vNegative, vResult));

    EXPECT_NEAR(vResult.dX, -0.6, 1e-14);
    EXPECT_NEAR(vResult.dY, -0.8, 1e-14);

    EXPECT_NEAR(length(vResult), 1.0, 1e-14);
}

TEST(NormalizationTests, RejectZeroVector)
{
    const SVector3 vZero{};

    SVector3 vResult{ 7.0, 8.0, 9.0 };

    EXPECT_FALSE(tryNormalize(vZero, vResult));

    // ¬ыходной параметр не должен измен€тьс€.
    EXPECT_DOUBLE_EQ(vResult.dX, 7.0);
    EXPECT_DOUBLE_EQ(vResult.dY, 8.0);
    EXPECT_DOUBLE_EQ(vResult.dZ, 9.0);
}

TEST(NormalizationTests, RejectNonFiniteVector)
{
    const double dInfinity = std::numeric_limits<double>::infinity();

    const double dNaN = std::numeric_limits<double>::quiet_NaN();

    const SVector3 vInfinity{ dInfinity, 1.0, 1.0 };

    const SVector3 vNaN{ 1.0, dNaN, 1.0 };

    SVector3 vResult{ 7.0, 8.0, 9.0 };

    EXPECT_FALSE(tryNormalize(vInfinity, vResult));
    EXPECT_FALSE(tryNormalize(vNaN, vResult));

    EXPECT_DOUBLE_EQ(vResult.dX, 7.0);
    EXPECT_DOUBLE_EQ(vResult.dY, 8.0);
    EXPECT_DOUBLE_EQ(vResult.dZ, 9.0);
}

TEST(NormalizationTests, ExtremeMagnitude)
{
    const SVector3 vLarge{ 1e200, 1e200, 0.0 };
    const SVector3 vSmall{ 1e-200, 1e-200, 0.0 };

    const double dMax = std::numeric_limits<double>::max();

    const SVector3 vExtreme{ dMax, dMax, 0.0 };

    const double dExpected = 1.0 / std::sqrt(2.0);

    SVector3 vResult{};

    ASSERT_TRUE(tryNormalize(vLarge, vResult));

    EXPECT_NEAR(vResult.dX, dExpected, 1e-14);
    EXPECT_NEAR(vResult.dY, dExpected, 1e-14);

    EXPECT_NEAR(length(vResult), 1.0, 1e-14);

    ASSERT_TRUE(tryNormalize(vSmall, vResult));

    EXPECT_NEAR(vResult.dX, dExpected, 1e-14);
    EXPECT_NEAR(vResult.dY, dExpected, 1e-14);

    EXPECT_NEAR(length(vResult), 1.0, 1e-14);

    ASSERT_TRUE(tryNormalize(vExtreme, vResult));

    EXPECT_NEAR(vResult.dX, dExpected, 1e-14);
    EXPECT_NEAR(vResult.dY, dExpected, 1e-14);

    EXPECT_NEAR(length(vResult), 1.0, 1e-14);
}

TEST(NormalizationTests, NormalizeInPlace)
{
    SVector3 vValue{ 3.0, 4.0, 0.0 };

    ASSERT_TRUE(tryNormalize(vValue, vValue));

    EXPECT_NEAR(vValue.dX, 0.6, 1e-14);
    EXPECT_NEAR(vValue.dY, 0.8, 1e-14);
    EXPECT_DOUBLE_EQ(vValue.dZ, 0.0);

    EXPECT_NEAR(length(vValue), 1.0, 1e-14);
}

// ==================================================
// Numerical comparison Ч Lesson 2
// ==================================================

TEST(AlmostEqualTests, DecimalSum)
{
    EXPECT_TRUE(almostEqual(0.1 + 0.2, 0.3, 1e-15, 1e-12));
}

TEST(AlmostEqualTests, NearZero)
{
    EXPECT_TRUE(almostEqual(1e-10, 0.0, 1e-9, 1e-6));
    EXPECT_FALSE(almostEqual(1e-5, 0.0, 1e-9, 1e-6));
}

TEST(AlmostEqualTests, RelativeScale)
{
    EXPECT_TRUE(almostEqual(1000000.0, 1000000.5, 1e-6, 1e-6));
    EXPECT_TRUE(almostEqual(1000000.5, 1000000.0, 1e-6, 1e-6));
}

TEST(AlmostEqualTests, PhysicalTolerance)
{
    EXPECT_FALSE(almostEqual(1000000.0, 1000000.5, 0.001, 0.0));
}

TEST(AlmostEqualTests, ExactAndBoundary)
{
    EXPECT_TRUE(almostEqual(1.0, 1.0, 0.0, 0.0));

    EXPECT_TRUE(almostEqual(0.0, -0.0, 0.0, 0.0));

    EXPECT_TRUE(almostEqual(1.0, 1.125, 0.125, 0.0));

    EXPECT_FALSE(almostEqual(1.0, 1.25, 0.125, 0.0));
}

TEST(AlmostEqualTests, InvalidInputs)
{
    const double dInfinity = std::numeric_limits<double>::infinity();

    const double dNaN = std::numeric_limits<double>::quiet_NaN();

    EXPECT_FALSE(almostEqual(dNaN, dNaN, 0.0, 0.0));

    EXPECT_FALSE(almostEqual(dInfinity, dInfinity, 0.0, 0.0));

    EXPECT_FALSE(almostEqual(1.0, 1.0, -1.0, 0.0));

    EXPECT_FALSE(almostEqual(1.0, 1.0, 0.0, -1.0));

    EXPECT_FALSE(almostEqual(1.0, 1.0, 0.0, 2.0));

    EXPECT_FALSE(almostEqual(1.0, 2.0, dInfinity, 0.0));

    EXPECT_FALSE(almostEqual(1.0, 2.0, 0.0, dNaN));
}

TEST(AlmostEqualTests, OppositeExtremeValues)
{
    const double dMax = std::numeric_limits<double>::max();

    EXPECT_FALSE(almostEqual(dMax, -dMax, dMax, 1.0));
}

// ==================================================
// Dot product, Angle, Projection Ч Lesson 3
// ==================================================

TEST(DotProductTests, OrdinaryVectors)
{
    const SVector3 vA{ 2.0, 3.0, 4.0 };
    const SVector3 vB{ 1.0, 5.0, 2.0 };

    EXPECT_DOUBLE_EQ(dot(vA, vB), 25.0);
}

TEST(DotProductTests, Commutativity)
{
    const SVector3 vA{ 2.0, -3.0, 4.0 };
    const SVector3 vB{ 1.0, 5.0, -2.0 };

    EXPECT_DOUBLE_EQ(dot(vA, vB), dot(vB, vA));
}

TEST(DotProductTests, ZeroOrthogonalAndOpposite)
{
    const SVector3 vA{ 1.0, 0.0, 0.0 };
    const SVector3 vB{ 0.0, 1.0, 0.0 };
    const SVector3 vZero{};

    EXPECT_DOUBLE_EQ(dot(vA, vB), 0.0);
    EXPECT_DOUBLE_EQ(dot(vA, vZero), 0.0);
    EXPECT_DOUBLE_EQ(dot(vA, -vA), -1.0);
}

TEST(DotProductTests, SquaredLength)
{
    const SVector3 vValue{ 3.0, 4.0, 0.0 };

    EXPECT_DOUBLE_EQ(dot(vValue, vValue), 25.0);

    EXPECT_DOUBLE_EQ(dot(vValue, vValue), lengthSquared(vValue));
}

TEST(AngleTests, OrdinaryAngle)
{
    const SVector3 vA{ 3.0, 4.0, 0.0 };
    const SVector3 vB{ 2.0, 0.0, 0.0 };

    double dAngle = 0.0;

    ASSERT_TRUE(tryAngleBetween(vA, vB, dAngle));

    EXPECT_NEAR(dAngle, std::acos(0.6), 1e-14);
}

TEST(AngleTests, PrincipalAngles)
{
    const SVector3 vX{ 1.0, 0.0, 0.0 };
    const SVector3 vY{ 0.0, 1.0, 0.0 };

    double dAngle = 0.0;

    ASSERT_TRUE(tryAngleBetween(vX, vX, dAngle));

    EXPECT_NEAR(dAngle, 0.0, 1e-14);

    ASSERT_TRUE(tryAngleBetween(vX, vY, dAngle));

    EXPECT_NEAR(dAngle, std::numbers::pi / 2.0, 1e-14);

    ASSERT_TRUE(tryAngleBetween(vX, -vX, dAngle));

    EXPECT_NEAR( dAngle, std::numbers::pi, 1e-14);
}

TEST(AngleTests, ExtremeMagnitudes)
{
    const SVector3 vA{ 1e200, 0.0, 0.0 };
    const SVector3 vB{ 0.0, 1e-200, 0.0 };

    double dAngle = 0.0;

    ASSERT_TRUE(tryAngleBetween(vA, vB, dAngle));

    EXPECT_NEAR( dAngle, std::numbers::pi / 2.0, 1e-14);
}

TEST(AngleTests, RejectInvalidVectors)
{
    const double dNaN = std::numeric_limits<double>::quiet_NaN();

    const SVector3 vA{ 1.0, 0.0, 0.0 };
    const SVector3 vZero{};
    const SVector3 vInvalid{ dNaN, 0.0, 0.0 };

    double dAngle = -1.0;

    EXPECT_FALSE(tryAngleBetween(vA, vZero, dAngle));

    EXPECT_DOUBLE_EQ(dAngle, -1.0);

    EXPECT_FALSE(tryAngleBetween(vInvalid, vA, dAngle));

    EXPECT_DOUBLE_EQ(dAngle, -1.0);
}

TEST(ProjectionTests, OrdinaryProjection)
{
    const SVector3 vA{ 3.0, 4.0, 0.0 };
    const SVector3 vAxis{ 2.0, 0.0, 0.0 };

    SVector3 vResult{};

    ASSERT_TRUE(
        tryProject(vA, vAxis, vResult));

    EXPECT_NEAR(vResult.dX, 3.0, 1e-14);
    EXPECT_DOUBLE_EQ(vResult.dY, 0.0);
    EXPECT_DOUBLE_EQ(vResult.dZ, 0.0);
}

TEST(ProjectionTests, AxisScaleInvariance)
{
    const SVector3 vA{ 3.0, 4.0, 0.0 };

    const SVector3 vAxisLarge{ 1e200, 0.0, 0.0 };
    const SVector3 vAxisSmall{ 1e-200, 0.0, 0.0 };
    const SVector3 vAxisNegative{ -2.0, 0.0, 0.0 };

    SVector3 vResult{};

    ASSERT_TRUE(
        tryProject(vA, vAxisLarge, vResult));

    EXPECT_NEAR(vResult.dX, 3.0, 1e-14);
    EXPECT_DOUBLE_EQ(vResult.dY, 0.0);
    EXPECT_DOUBLE_EQ(vResult.dZ, 0.0);

    ASSERT_TRUE(
        tryProject(vA, vAxisSmall, vResult));

    EXPECT_NEAR(vResult.dX, 3.0, 1e-14);
    EXPECT_DOUBLE_EQ(vResult.dY, 0.0);
    EXPECT_DOUBLE_EQ(vResult.dZ, 0.0);

    ASSERT_TRUE(
        tryProject(vA, vAxisNegative, vResult));

    EXPECT_NEAR(vResult.dX, 3.0, 1e-14);
    EXPECT_DOUBLE_EQ(vResult.dY, 0.0);
    EXPECT_DOUBLE_EQ(vResult.dZ, 0.0);
}

TEST(ProjectionTests, ZeroAndNegativeProjection)
{
    const SVector3 vAxis{ 1.0, 0.0, 0.0 };

    SVector3 vResult{};

    ASSERT_TRUE(tryProject(SVector3{}, vAxis, vResult));

    EXPECT_DOUBLE_EQ(length(vResult), 0.0);

    ASSERT_TRUE(tryProject(SVector3{ -3.0, 4.0, 0.0 }, vAxis, vResult));

    EXPECT_NEAR(vResult.dX, -3.0, 1e-14);
    EXPECT_DOUBLE_EQ(vResult.dY, 0.0);
    EXPECT_DOUBLE_EQ(vResult.dZ, 0.0);
}

TEST(ProjectionTests, DecompositionAndOrthogonality)
{
    const SVector3 vA{ 3.0, 4.0, 5.0 };
    const SVector3 vAxis{ 1.0, 2.0, 1.0 };

    SVector3 vProjected{};
    SVector3 vRejected{};

    ASSERT_TRUE(tryProject(vA, vAxis, vProjected));

    ASSERT_TRUE(tryReject(vA, vAxis, vRejected));

    const SVector3 vReconstructed = vProjected + vRejected;

    EXPECT_NEAR(vReconstructed.dX, vA.dX, 1e-13);

    EXPECT_NEAR( vReconstructed.dY, vA.dY, 1e-13);

    EXPECT_NEAR( vReconstructed.dZ, vA.dZ, 1e-13);

    EXPECT_NEAR(dot(vRejected, vAxis), 0.0, 1e-13);
}

TEST(ProjectionTests, RejectInvalidInput)
{
    const double dNaN = std::numeric_limits<double>::quiet_NaN();

    const SVector3 vA{ 3.0, 4.0, 0.0 };
    const SVector3 vAxis{ 1.0, 0.0, 0.0 };
    const SVector3 vZero{};
    const SVector3 vInvalid{ dNaN, 0.0, 0.0 };

    SVector3 vResult{ 7.0, 8.0, 9.0 };

    EXPECT_FALSE(tryProject(vA, vZero, vResult));

    EXPECT_FALSE(tryProject(vInvalid, vAxis, vResult));

    EXPECT_FALSE(tryReject(vA, vZero, vResult));

    EXPECT_DOUBLE_EQ(vResult.dX, 7.0);
    EXPECT_DOUBLE_EQ(vResult.dY, 8.0);
    EXPECT_DOUBLE_EQ(vResult.dZ, 9.0);
}

TEST(ProjectionTests, RejectOverflow)
{
    const double dMax = std::numeric_limits<double>::max();

    const SVector3 vA{ dMax, dMax, 0.0 };
    const SVector3 vAxis{ 1.0, 1.0, 0.0 };

    SVector3 vResult{ 7.0, 8.0, 9.0 };

    EXPECT_FALSE(tryProject(vA, vAxis, vResult));

    EXPECT_DOUBLE_EQ(vResult.dX, 7.0);
    EXPECT_DOUBLE_EQ(vResult.dY, 8.0);
    EXPECT_DOUBLE_EQ(vResult.dZ, 9.0);
}

TEST(ProjectionTests, InPlaceOperations)
{
    const SVector3 vAxis{ 2.0, 0.0, 0.0 };

    SVector3 vValue{ 3.0, 4.0, 0.0 };

    ASSERT_TRUE(tryProject(vValue, vAxis, vValue));

    EXPECT_NEAR(vValue.dX, 3.0, 1e-14);
    EXPECT_DOUBLE_EQ(vValue.dY, 0.0);
    EXPECT_DOUBLE_EQ(vValue.dZ, 0.0);

    vValue = { 3.0, 4.0, 0.0 };

    ASSERT_TRUE(tryReject(vValue, vAxis, vValue));

    EXPECT_DOUBLE_EQ(vValue.dX, 0.0);
    EXPECT_NEAR(vValue.dY, 4.0, 1e-14);
    EXPECT_DOUBLE_EQ(vValue.dZ, 0.0);
}




// ==================================================
// Compile-time API validation
// ==================================================

template<class T>
concept CSelfAddable = requires(T tValue)
{
    tValue + tValue;
};

static_assert(CSelfAddable<SVector3>);
static_assert(!CSelfAddable<SPoint3>);

static_assert(std::is_same_v<decltype(SPoint3{} - SPoint3{}),SVector3>);

static_assert(std::is_same_v<decltype(SPoint3{} + SVector3{}), SPoint3>);