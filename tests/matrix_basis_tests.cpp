#include <fortrend/math/matrix_basis.h>

#include <gtest/gtest.h>

#include <array>
#include <limits>

namespace fortrend::math::tests
{

    constexpr double kTolerance = 1e-12;


    template<std::size_t N>
    void expectArrayNear(
        const std::array<double, N>& aActual,
        const std::array<double, N>& aExpected)
    {
        for (std::size_t i = 0; i < N; ++i)
        {
            EXPECT_NEAR(
                aActual[i],
                aExpected[i],
                kTolerance);
        }
    }


    TEST(MatrixBasis, ChangeBetweenBases)
    {
        const SMatrix2 mSource{ {2, 1, 0, 1} };
        const SMatrix2 mTarget{ {0, -1, 1, 0} };

        SMatrix2 mConversion{};

        ASSERT_TRUE(tryChangeBasis(
            mSource,
            mTarget,
            kTolerance,
            mConversion));

        const std::array<double, 2> aSource{ 1, 3 };
        const std::array<double, 2> aExpected{ 3, -5 };

        const auto aTarget = mConversion * aSource;

        expectArrayNear(aTarget, aExpected);

        expectArrayNear(
            mSource * aSource,
            mTarget * aTarget);
    }


    TEST(MatrixBasis, SameBasis)
    {
        const SMatrix2 mBasis{ {2, 1, 0, 1} };

        SMatrix2 mResult{};

        ASSERT_TRUE(tryChangeBasis(
            mBasis,
            mBasis,
            kTolerance,
            mResult));

        expectArrayNear(
            mResult.aValues,
            identityMatrix<2>().aValues);
    }


    TEST(MatrixBasis, ReverseConversion)
    {
        const SMatrix2 mA{ {2, 1, 0, 1} };
        const SMatrix2 mB{ {0, -1, 1, 0} };

        SMatrix2 mAtoB{};
        SMatrix2 mBtoA{};

        ASSERT_TRUE(tryChangeBasis(
            mA, mB, kTolerance, mAtoB));

        ASSERT_TRUE(tryChangeBasis(
            mB, mA, kTolerance, mBtoA));

        const std::array<double, 2> aOriginal{ 5, 7 };

        const auto aRestored =
            mBtoA * (mAtoB * aOriginal);

        expectArrayNear(aRestored, aOriginal);
    }


    TEST(MatrixBasis, RejectsSingularSource)
    {
        const SMatrix2 mSingular{ {1, 2, 2, 4} };

        SMatrix2 mResult{};

        EXPECT_FALSE(tryChangeBasis(
            mSingular,
            identityMatrix<2>(),
            kTolerance,
            mResult));
    }


    TEST(MatrixBasis, RejectsSingularTarget)
    {
        const SMatrix2 mSingular{ {1, 2, 2, 4} };

        SMatrix2 mResult{};

        EXPECT_FALSE(tryChangeBasis(
            identityMatrix<2>(),
            mSingular,
            kTolerance,
            mResult));
    }


    TEST(MatrixBasis, OperatorInAnotherBasis)
    {
        const SMatrix2 mBasis{ {2, 1, 0, 1} };
        const SMatrix2 mOperator{ {2, 0, 0, 1} };

        SMatrix2 mResult{};

        ASSERT_TRUE(tryExpressOperator(
            mOperator,
            mBasis,
            kTolerance,
            mResult));

        const SMatrix2 mExpected
        { {
            2.0, 0.5,
            0.0, 1.0
        } };

        expectArrayNear(
            mResult.aValues,
            mExpected.aValues);

        const std::array<double, 2> aLocal{ 1, 3 };

        expectArrayNear(
            mBasis * (mResult * aLocal),
            mOperator * (mBasis * aLocal));
    }


    TEST(MatrixLayout, ColumnMajorConversion)
    {
        const SMatrix3 mMatrix
        { {
            1, 2, 3,
            4, 5, 6,
            7, 8, 9
        } };

        const std::array<double, 9> aExpected
        {
            1, 4, 7,
            2, 5, 8,
            3, 6, 9
        };

        EXPECT_EQ(
            toColumnMajor(mMatrix),
            aExpected);
    }


    TEST(MatrixLayout, RoundTrip)
    {
        const SMatrix3 mMatrix
        { {
            1, 2, 3,
            4, 5, 6,
            7, 8, 9
        } };

        const auto aColumnMajor =
            toColumnMajor(mMatrix);

        const auto mRestored =
            fromColumnMajor<3>(aColumnMajor);

        EXPECT_EQ(
            mRestored.aValues,
            mMatrix.aValues);
    }


    TEST(MatrixLayout, NonCommutingTransforms)
    {
        const SMatrix4 mTranslation
        { {
            1, 0, 0, 10,
            0, 1, 0, 20,
            0, 0, 1,  0,
            0, 0, 0,  1
        } };

        const SMatrix4 mRotation
        { {
            0, -1, 0, 0,
            1,  0, 0, 0,
            0,  0, 1, 0,
            0,  0, 0, 1
        } };

        const std::array<double, 4> aPoint
        {
            1, 0, 0, 1
        };

        const std::array<double, 4> aExpectedTR
        {
            10, 21, 0, 1
        };

        const std::array<double, 4> aExpectedRT
        {
            -20, 11, 0, 1
        };

        const auto mTR =
            mTranslation * mRotation;

        const auto mRT =
            mRotation * mTranslation;

        expectArrayNear(mTR * aPoint, aExpectedTR);
        expectArrayNear(mRT * aPoint, aExpectedRT);

        const auto mRestored =
            fromColumnMajor<4>(toColumnMajor(mTR));

        expectArrayNear(
            mRestored * aPoint,
            aExpectedTR);
    }


    TEST(MatrixEigenvalues, KnownEigenvectors)
    {
        const SMatrix2 mMatrix
        { {
            5, 2,
            2, 5
        } };

        const std::array<double, 2> aVector1{ 1, 1 };
        const std::array<double, 2> aVector2{ -1, 1 };

        const std::array<double, 2> aExpected1{ 7, 7 };
        const std::array<double, 2> aExpected2{ -3, 3 };

        expectArrayNear(
            mMatrix * aVector1,
            aExpected1);

        expectArrayNear(
            mMatrix * aVector2,
            aExpected2);
    }


    TEST(MatrixBasis, RejectsNaN)
    {
        SMatrix2 mBasis = identityMatrix<2>();

        mBasis.at(0, 0) =
            std::numeric_limits<double>::quiet_NaN();

        SMatrix2 mResult{};

        EXPECT_FALSE(tryChangeBasis(
            mBasis,
            identityMatrix<2>(),
            kTolerance,
            mResult));
    }


    TEST(MatrixBasis, PreservesOutputOnFailure)
    {
        const SMatrix2 mSingular{ {1, 2, 2, 4} };

        SMatrix2 mResult{ {3, 4, 5, 6} };

        const SMatrix2 mOriginal = mResult;

        ASSERT_FALSE(tryChangeBasis(
            identityMatrix<2>(),
            mSingular,
            kTolerance,
            mResult));

        EXPECT_EQ(
            mResult.aValues,
            mOriginal.aValues);
    }

} // namespace fortrend::math::tests