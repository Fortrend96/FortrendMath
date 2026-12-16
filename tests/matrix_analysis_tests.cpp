#include "fortrend/math/matrix_analysis.h"

#include <gtest/gtest.h>

#include <limits>

using namespace fortrend::math;


static_assert(
    determinant(SMatrix2{ {
        2.0, 1.0,
        1.0, 3.0
    } }
    ) == 5.0);


static_assert(
    determinant(SMatrix3{ {
        1.0, 2.0, 3.0,
        0.0, 1.0, 4.0,
        5.0, 6.0, 0.0
    } }
    ) == 1.0);


static_assert(determinant(identityMatrix<4>()) == 1.0);


TEST(DeterminantTests, KnownMatrix2)
{
    const SMatrix2 mA{ {
        2.0, 1.0,
        1.0, 3.0
    } };

    EXPECT_DOUBLE_EQ(determinant(mA), 5.0);
}


TEST(DeterminantTests, KnownMatrix3)
{
    const SMatrix3 mA{ {
        1.0, 2.0, 3.0,
        0.0, 1.0, 4.0,
        5.0, 6.0, 0.0
    } };

    EXPECT_DOUBLE_EQ(determinant(mA), 1.0);
}


TEST(DeterminantTests, KnownMatrix4)
{
    const SMatrix4 mA{ {
        1.0, 0.0,  0.0, 10.0,
        0.0, 2.0,  0.0, 20.0,
        0.0, 0.0, -3.0, 30.0,
        0.0, 0.0,  0.0,  1.0
    } };

    const SMatrix4 mRowSwap{ {
        0.0, 1.0, 0.0, 0.0,
        1.0, 0.0, 0.0, 0.0,
        0.0, 0.0, 1.0, 0.0,
        0.0, 0.0, 0.0, 1.0
    } };

    EXPECT_DOUBLE_EQ(determinant(mA), -6.0);

    EXPECT_DOUBLE_EQ(determinant(mRowSwap), -1.0);
}


TEST(DeterminantTests, ReflectionAndRowSwap)
{
    const SMatrix3 mReflection{ {
       -1.0, 0.0, 0.0,
        0.0, 1.0, 0.0,
        0.0, 0.0, 1.0
    } };

    const SMatrix2 mA{ {
        2.0, 1.0,
        1.0, 3.0
    } };

    const SMatrix2 mSwapped{ {
        1.0, 3.0,
        2.0, 1.0
    } };

    EXPECT_DOUBLE_EQ(determinant(mReflection), -1.0);

    EXPECT_DOUBLE_EQ(determinant(mSwapped), -determinant(mA));
}


TEST(DeterminantTests, Multiplicativity)
{
    const SMatrix2 mA{ {
        1.0, 2.0,
        3.0, 4.0
    } };

    const SMatrix2 mB{ {
        5.0, 6.0,
        7.0, 8.0
    } };

    EXPECT_DOUBLE_EQ(determinant(mA * mB), determinant(mA) * determinant(mB));
}


TEST(DeterminantTests, SingularMatrix)
{
    const SMatrix3 mA{ {
        1.0, 2.0, 3.0,
        2.0, 4.0, 6.0,
        0.0, 0.0, 0.0
    } };

    EXPECT_DOUBLE_EQ(determinant(mA), 0.0);
}


template<std::size_t N>
void checkRank(
    const SMatrix<N>& mMatrix,
    std::size_t nExpected,
    double dTolerance = 1e-12)
{
    std::size_t nRank = N + 1;

    ASSERT_TRUE(tryEstimateRank(mMatrix, dTolerance, nRank));

    EXPECT_EQ(nRank, nExpected);
}


TEST(MatrixRankTests, IdentityAndZero)
{
    checkRank(identityMatrix<2>(), 2);
    checkRank(identityMatrix<3>(), 3);
    checkRank(identityMatrix<4>(), 4);

    checkRank(SMatrix2{}, 0);
    checkRank(SMatrix3{}, 0);
    checkRank(SMatrix4{}, 0);
}


TEST(MatrixRankTests, DependentRows)
{
    const SMatrix3 mA{ {
        1.0, 2.0, 3.0,
        2.0, 4.0, 6.0,
        0.0, 0.0, 0.0
    } };

    const SMatrix3 mB{ {
        1.0, 2.0, 3.0,
        2.0, 4.0, 6.0,
        0.0, 1.0, 1.0
    } };

    checkRank(mA, 1);
    checkRank(mB, 2);
}


TEST(MatrixRankTests, PivotingAndSkippedColumn)
{
    const SMatrix2 mA{ {
        0.0, 1.0,
        1.0, 0.0
    } };

    const SMatrix3 mB{ {
        0.0, 1.0, 0.0,
        0.0, 0.0, 1.0,
        0.0, 0.0, 0.0
    } };

    checkRank(mA, 2);
    checkRank(mB, 2);
}


TEST(MatrixRankTests, ToleranceDependentRank)
{
    const SMatrix3 mA{ {
        1.0, 0.0, 0.0,
        0.0, 1.0, 0.0,
        0.0, 0.0, 1e-14
    } };

    checkRank(mA, 2, 1e-12);
    checkRank(mA, 3, 1e-16);
}


TEST(MatrixRankTests, SmallUniformScale)
{
    const SMatrix3 mA{ {
        1e-200, 0.0,    0.0,
        0.0,    1e-200, 0.0,
        0.0,    0.0,    1e-200
    } };

    checkRank(mA, 3);
}


TEST(MatrixRankTests, RejectInvalidInput)
{
    const double dNaN = std::numeric_limits<double>::quiet_NaN();

    const double dInfinity = std::numeric_limits<double>::infinity();

    const SMatrix2 mInvalid{ {
        dNaN, 0.0,
        0.0,  1.0
    } };

    const SMatrix2 mInfinite{ {
        dInfinity, 0.0,
        0.0,       1.0
    } };

    std::size_t nRank = 123;

    EXPECT_FALSE(tryEstimateRank(mInvalid, 1e-12, nRank));

    EXPECT_FALSE(tryEstimateRank(mInfinite, 1e-12, nRank));

    EXPECT_FALSE(tryEstimateRank(identityMatrix<2>(), -1.0, nRank));

    EXPECT_FALSE(tryEstimateRank(identityMatrix<2>(), dNaN, nRank));

    EXPECT_FALSE(tryEstimateRank(identityMatrix<2>(), 1.0, nRank));

    EXPECT_EQ(nRank, 123);
}