#include "fortrend/math/linear_transform.h"

#include <gtest/gtest.h>
#include <numbers>
#include <random>



using namespace fortrend::math;

TEST(LinearTransform, ShearX2D)
{
    const auto mShear = makeShearX2D(0.5);

    const TVector<2> vPoint{ 2.0, 3.0 };

    const auto vResult = mShear * vPoint;

    EXPECT_NEAR(vResult[0], 3.5, 1e-12);
    EXPECT_NEAR(vResult[1], 3.0, 1e-12);
}



TEST(LinearTransform, Rotation90Degrees)
{
    const auto mRotation = makeRotation2D(std::numbers::pi_v<double> / 2.0);

    const TVector<2> vXAxis{ 1.0, 0.0 };

    const auto vResult = mRotation * vXAxis;

    EXPECT_NEAR(vResult[0], 0.0, 1e-12);
    EXPECT_NEAR(vResult[1], 1.0, 1e-12);
}


TEST(LinearTransform, CompositionOrder)
{
    const auto mScale = makeScale2D(2.0, 1.0);

    const auto mRotation = makeRotation2D(std::numbers::pi_v<double> / 2.0);

    const TVector<2> vPoint{ 1.0, 1.0 };

    const auto vScaleThenRotate = (mRotation * mScale) * vPoint;

    const auto vRotateThenScale = (mScale * mRotation) * vPoint;

    EXPECT_NEAR(vScaleThenRotate[0], -1.0, 1e-12);
    EXPECT_NEAR(vScaleThenRotate[1], 2.0, 1e-12);

    EXPECT_NEAR(vRotateThenScale[0], -2.0, 1e-12);
    EXPECT_NEAR(vRotateThenScale[1], 1.0, 1e-12);
}

TEST(MatrixAlgebra, CompositionProperty)
{
    std::mt19937 oRandom(17);

    std::uniform_int_distribution<int> oDist(-5, 5);

    auto next = [&]()
        {
            return static_cast<double>(oDist(oRandom));
        };

    for (int nCase = 0; nCase < 1000; ++nCase)
    {
        SMatrix<2> mA{};
        SMatrix<2> mB{};

        for (auto& dValue : mA.aValues)
            dValue = next();

        for (auto& dValue : mB.aValues)
            dValue = next();

        const TVector<2> vPoint{
            next(),
            next()
        };

        const auto vLeft = (mA * mB) * vPoint;
        const auto vRight = mA * (mB * vPoint);

        for (std::size_t i = 0; i < 2; ++i)
        {
            EXPECT_NEAR(vLeft[i], vRight[i], 1e-12) << "Case: " << nCase << ", component: " << i;
        }
    }
}