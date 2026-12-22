#include <fortrend/math/matrix_inverse.h>

#include <gtest/gtest.h>

#include <array>
#include <limits>

namespace fortrend::math::tests
{
    constexpr double kTolerance = 1e-12;

    template<std::size_t N>
    void expectIdentity(const SMatrix<N>& mMatrix)
    {
        for (std::size_t i = 0; i < N; ++i)
        {
            for (std::size_t j = 0; j < N; ++j)
            {
                const double dExpected =
                    i == j ? 1.0 : 0.0;

                EXPECT_NEAR(
                    mMatrix.at(i, j),
                    dExpected,
                    kTolerance);
            }
        }
    }

    template<std::size_t N>
    void expectInverse(const SMatrix<N>& mMatrix)
    {
        SMatrix<N> mInverse{};

        ASSERT_TRUE(tryInverse( mMatrix, kTolerance, mInverse));

        expectIdentity(mMatrix * mInverse);
        expectIdentity(mInverse * mMatrix);
    }


    TEST(MatrixInverse, Transpose2x2)
    {
        const SMatrix2 mMatrix
        { {
            1, 2,
            3, 4
        } };

        const SMatrix2 mExpected
        { {
            1, 3,
            2, 4
        } };

        EXPECT_EQ(transpose(mMatrix).aValues, mExpected.aValues);
    }


    TEST(MatrixInverse, DoubleTranspose)
    {
        const SMatrix3 mMatrix
        { {
            1, 2, 3,
            4, 5, 6,
            7, 8, 9
        } };

        EXPECT_EQ(transpose(transpose(mMatrix)).aValues, mMatrix.aValues);
    }


    TEST(MatrixInverse, Identity)
    {
        expectInverse(identityMatrix<4>());
    }


    TEST(MatrixInverse, Known2x2)
    {
        const SMatrix2 mMatrix
        { {
            4, 7,
            2, 6
        } };

        SMatrix2 mInverse{};

        ASSERT_TRUE(tryInverse(
            mMatrix,
            kTolerance,
            mInverse));

        EXPECT_NEAR(mInverse.at(0, 0), 0.6, kTolerance);
        EXPECT_NEAR(mInverse.at(0, 1), -0.7, kTolerance);
        EXPECT_NEAR(mInverse.at(1, 0), -0.2, kTolerance);
        EXPECT_NEAR(mInverse.at(1, 1), 0.4, kTolerance);
    }


    TEST(MatrixInverse, General3x3)
    {
        const SMatrix3 mMatrix
        { {
            3, 0, 2,
            2, 0, -2,
            0, 1, 1
        } };

        expectInverse(mMatrix);
    }


    TEST(MatrixInverse, General4x4)
    {
        const SMatrix4 mMatrix
        { {
            4, 1, 0, 2,
            0, 3, 1, 0,
            1, 0, 5, 1,
            0, 1, 0, 4
        } };

        expectInverse(mMatrix);
    }


    TEST(MatrixInverse, SingularMatrix)
    {
        const SMatrix2 mMatrix
        { {
            1, 2,
            2, 4
        } };

        SMatrix2 mInverse{};

        EXPECT_FALSE(tryInverse( mMatrix, kTolerance, mInverse));
    }


    TEST(MatrixInverse, RequiresPivoting)
    {
        const SMatrix2 mMatrix
        { {
            0, 1,
            1, 2
        } };

        expectInverse(mMatrix);
    }


    TEST(MatrixInverse, SmallScale)
    {
        const SMatrix2 mMatrix
        { {
            1e-200, 0,
            0, 1e-200
        } };

        expectInverse(mMatrix);
    }


    TEST(MatrixInverse, LargeScale)
    {
        const SMatrix2 mMatrix
        { {
            1e200, 0,
            0, 1e200
        } };

        expectInverse(mMatrix);
    }


    TEST(MatrixInverse, RejectsNaN)
    {
        SMatrix2 mMatrix = identityMatrix<2>();

        mMatrix.at(0, 0) =
            std::numeric_limits<double>::quiet_NaN();

        SMatrix2 mInverse{};

        EXPECT_FALSE(tryInverse(mMatrix, kTolerance, mInverse));
    }


    TEST(MatrixInverse, RejectsInfinity)
    {
        SMatrix2 mMatrix = identityMatrix<2>();

        mMatrix.at(1, 0) = std::numeric_limits<double>::infinity();

        SMatrix2 mInverse{};

        EXPECT_FALSE(tryInverse(mMatrix, kTolerance, mInverse));
    }


    TEST(MatrixInverse, RotationIsOrthogonal)
    {
        const SMatrix2 mRotation
        { {
            0, -1,
            1,  0
        } };

        EXPECT_TRUE(isOrthogonal(mRotation, kTolerance));

        expectIdentity(transpose(mRotation) * mRotation);
    }


    TEST(MatrixInverse, ReflectionIsOrthogonal)
    {
        const SMatrix2 mReflection
        { {
            -1, 0,
             0, 1
        } };

        EXPECT_TRUE(isOrthogonal(mReflection, kTolerance));
    }


    TEST(MatrixInverse, ScaleIsNotOrthogonal)
    {
        const SMatrix2 mScale
        { {
            2, 0,
            0, 3
        } };

        EXPECT_FALSE(isOrthogonal(mScale, kTolerance));
    }


    TEST(MatrixInverse, AffineRoundTrip)
    {
        const SMatrix4 mModel
        { {
            2, 0, 0, 10,
            0, 3, 0, 20,
            0, 0, 4, 30,
            0, 0, 0, 1
        } };

        SMatrix4 mInverse{};

        ASSERT_TRUE(tryInverseAffine(mModel, kTolerance, mInverse));

        const std::array<double, 4> aPoint
        {
            1, 2, 3, 1
        };

        const auto aWorld = mModel * aPoint;
        const auto aRestored = mInverse * aWorld;

        for (std::size_t i = 0; i < 4; ++i)
        {
            EXPECT_NEAR(aRestored[i], aPoint[i], kTolerance);
        }
    }


    TEST(MatrixInverse, NormalRemainsPerpendicular)
    {
        const SMatrix3 mScale
        { {
            2, 0, 0,
            0, 1, 0,
            0, 0, 1
        } };

        SMatrix3 mNormalMatrix{};

        ASSERT_TRUE(tryNormalMatrix( mScale, kTolerance, mNormalMatrix));

        const auto aTangent = mScale * std::array<double, 3>{1, 1, 0};

        const auto aNormal = mNormalMatrix * std::array<double, 3>{-1, 1, 0};

        double dDot = 0.0;

        for (std::size_t i = 0; i < 3; ++i)
        {
            dDot += aNormal[i] * aTangent[i];
        }

        EXPECT_NEAR(dDot, 0.0, kTolerance);
    }


    TEST(MatrixInverse, FailurePreservesOutput)
    {
        const SMatrix2 mSingular
        { {
            1, 2,
            2, 4
        } };

        SMatrix2 mResult = identityMatrix<2>();
        const SMatrix2 mOriginal = mResult;

        ASSERT_FALSE(tryInverse(mSingular, kTolerance, mResult));

        EXPECT_EQ(mResult.aValues, mOriginal.aValues);
    }


    TEST(MatrixInverse, InPlaceInverse)
    {
        SMatrix2 mMatrix
        { {
            4, 7,
            2, 6
        } };

        const SMatrix2 mOriginal = mMatrix;

        ASSERT_TRUE(tryInverse(mMatrix, kTolerance, mMatrix));

        expectIdentity(mOriginal * mMatrix);
    }


    TEST(MatrixInverse, LargeAffineTranslation)
    {
        SMatrix4 mMatrix = identityMatrix<4>();

        mMatrix.at(0, 3) = 1e15;

        SMatrix4 mInverse{};

        ASSERT_TRUE(tryInverseAffine(mMatrix, kTolerance, mInverse));

        EXPECT_DOUBLE_EQ( mInverse.at(0, 3), -1e15);
    }

} // namespace fortrend::math::tests