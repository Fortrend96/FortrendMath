#include "fortrend/math/geometry.h"

#include <gtest/gtest.h>
#include <type_traits>

using fortrend::math::SPoint3;
using fortrend::math::SVector3;

TEST(Vector3Tests, DefaultVectorIsZero)
{
    const SVector3 vValue{};

    EXPECT_DOUBLE_EQ(vValue.dX, 0.0);
    EXPECT_DOUBLE_EQ(vValue.dY, 0.0);
    EXPECT_DOUBLE_EQ(vValue.dZ, 0.0);
}

TEST(Vector3Tests, Addition)
{
    const SVector3 vA(1.0, 2.0, 3.0);
    const SVector3 vB(4.0, 5.0, 6.0);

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

template<class T>
concept CSelfAddable = requires(T tValue)
{
    tValue + tValue;
};

static_assert(CSelfAddable<SVector3>);
static_assert(!CSelfAddable<SPoint3>);

static_assert(std::is_same_v<decltype(SPoint3{} - SPoint3{}), SVector3>);
static_assert(std::is_same_v<decltype(SPoint3{} + SVector3{}), SPoint3>);