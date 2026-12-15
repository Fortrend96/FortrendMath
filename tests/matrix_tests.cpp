#include "fortrend/math/matrix.h"

#include <gtest/gtest.h>

#include <array>

using namespace fortrend::math;


constexpr SMatrix2 mCompileTimeA{ {
    1.0, 2.0,
    3.0, 4.0
} };

constexpr SMatrix2 mCompileTimeB{ {
    5.0, 6.0,
    7.0, 8.0
} };

constexpr SMatrix2 mCompileTimeResult = mCompileTimeA * mCompileTimeB;

static_assert(mCompileTimeResult.at(0, 0) == 19.0);

static_assert(mCompileTimeResult.at(1, 1) == 50.0);


TEST(MatrixTests, DefaultMatrixIsZero)
{
    const SMatrix4 mMatrix{};

    for (const double dValue : mMatrix.aValues)
    {
        EXPECT_DOUBLE_EQ(dValue, 0.0);
    }
}


TEST(MatrixTests, RowMajorStorage)
{
    SMatrix3 mMatrix{};

    mMatrix.at(1, 2) = 42.0;

    EXPECT_DOUBLE_EQ(mMatrix.aValues[5], 42.0);

    EXPECT_DOUBLE_EQ(mMatrix.at(1, 2), 42.0);
}


TEST(MatrixTests, Multiply2x2)
{
    const SMatrix2 mA{ {
        1.0, 2.0,
        3.0, 4.0
    } };

    const SMatrix2 mB{ {
        5.0, 6.0,
        7.0, 8.0
    } };

    const SMatrix2 mExpected{ {
        19.0, 22.0,
        43.0, 50.0
    } };

    EXPECT_EQ((mA * mB).aValues, mExpected.aValues);
}


TEST(MatrixTests, MultiplicationIsNotCommutative)
{
    const SMatrix2 mA{ {
        1.0, 2.0,
        3.0, 4.0
    } };

    const SMatrix2 mB{ {
        5.0, 6.0,
        7.0, 8.0
    } };

    const SMatrix2 mExpected{ {
        23.0, 34.0,
        31.0, 46.0
    } };

    EXPECT_EQ((mB * mA).aValues, mExpected.aValues);

    EXPECT_NE((mA * mB).aValues, (mB * mA).aValues);
}


TEST(MatrixTests, MultiplyVector2)
{
    const SMatrix2 mMatrix{ {
        2.0, 3.0,
        4.0, 5.0
    } };

    const std::array<double, 2> aVector{ 10.0, 20.0 };

    const std::array<double, 2> aExpected{ 80.0, 140.0 };

    EXPECT_EQ(mMatrix * aVector, aExpected);
}


TEST(MatrixTests, RotateVector3)
{
    const SMatrix3 mRotation{ {
        0.0, -1.0, 0.0,
        1.0,  0.0, 0.0,
        0.0,  0.0, 1.0
    } };

    const std::array<double, 3> aVector{ 3.0, 4.0, 7.0 };

    const std::array<double, 3> aExpected{ -4.0, 3.0, 7.0 };

    EXPECT_EQ( mRotation * aVector,  aExpected);
}


template<std::size_t N>
void checkIdentity()
{
    SMatrix<N> mMatrix{};

    for (std::size_t i = 0; i < N * N; ++i)
    {
        mMatrix.aValues[i] = static_cast<double>(i + 1);
    }

    const SMatrix<N> mIdentity = identityMatrix<N>();

    EXPECT_EQ((mIdentity * mMatrix).aValues, mMatrix.aValues);

    EXPECT_EQ((mMatrix * mIdentity).aValues, mMatrix.aValues);
}


TEST(MatrixTests, IdentityAllDimensions)
{
    checkIdentity<2>();
    checkIdentity<3>();
    checkIdentity<4>();
}


TEST(MatrixTests, TranslationPointAndVector)
{
    const SMatrix4 mTranslation{ {
        1.0, 0.0, 0.0, 10.0,
        0.0, 1.0, 0.0, 20.0,
        0.0, 0.0, 1.0, 30.0,
        0.0, 0.0, 0.0,  1.0
    } };

    const std::array<double, 4> aPoint{ 1.0, 2.0, 3.0, 1.0 };

    const std::array<double, 4> aDirection{ 1.0, 2.0, 3.0, 0.0 };

    const std::array<double, 4> aExpected{ 11.0, 22.0, 33.0, 1.0 };

    EXPECT_EQ(mTranslation * aPoint, aExpected);

    EXPECT_EQ(mTranslation * aDirection, aDirection);
}


TEST(MatrixTests, TransformationOrder)
{
    const SMatrix2 mRotation{ {
        0.0, -1.0,
        1.0,  0.0
    } };

    const SMatrix2 mScale{ {
        2.0, 0.0,
        0.0, 1.0
    } };

    const std::array<double, 2> aVector{1.0, 1.0};

    const std::array<double, 2> aRS{-1.0, 2.0 };

    const std::array<double, 2> aSR{-2.0, 1.0 };

    EXPECT_EQ((mRotation * mScale) * aVector, aRS);

    EXPECT_EQ((mScale * mRotation) * aVector, aSR);
}


TEST(MatrixTests, ComposedTransformation4x4)
{
    const SMatrix4 mTranslation{ {
        1.0, 0.0, 0.0, 10.0,
        0.0, 1.0, 0.0, 20.0,
        0.0, 0.0, 1.0, 30.0,
        0.0, 0.0, 0.0,  1.0
    } };

    const SMatrix4 mScale{ {
        2.0, 0.0, 0.0, 0.0,
        0.0, 3.0, 0.0, 0.0,
        0.0, 0.0, 4.0, 0.0,
        0.0, 0.0, 0.0, 1.0
    } };

    const std::array<double, 4> aPoint{ 1.0, 2.0, 3.0, 1.0 };

    const std::array<double, 4> aExpected{ 12.0, 26.0, 42.0, 1.0 };

    const SMatrix4 mCombined = mTranslation * mScale;

    EXPECT_EQ(mCombined * aPoint, aExpected);

    EXPECT_EQ(mCombined * aPoint, mTranslation * (mScale * aPoint));
}