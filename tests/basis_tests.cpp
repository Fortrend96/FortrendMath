#include "fortrend/math/basis.h"

#include <gtest/gtest.h>

#include <cmath>
#include <limits>

using namespace fortrend::math;


// ==================================================
// Basis conversion
// ==================================================

TEST(BasisConversionTests, IdentityBasis)
{
    const SBasis3 sBasis{};
    const SVector3 vLocal{ 2.0, 3.0, 4.0 };

    const SVector3 vWorld = fromBasis(sBasis, vLocal);

    EXPECT_DOUBLE_EQ(vWorld.dX, 2.0);
    EXPECT_DOUBLE_EQ(vWorld.dY, 3.0);
    EXPECT_DOUBLE_EQ(vWorld.dZ, 4.0);
}


TEST(BasisConversionTests, RotatedBasis)
{
    const SBasis3 sBasis{
        {0.0, 1.0, 0.0},
        {-1.0, 0.0, 0.0},
        {0.0, 0.0, 1.0}
    };

    const SVector3 vLocal{ 2.0, 3.0, 4.0 };

    const SVector3 vWorld = fromBasis(sBasis, vLocal);

    EXPECT_DOUBLE_EQ(vWorld.dX, -3.0);
    EXPECT_DOUBLE_EQ(vWorld.dY, 2.0);
    EXPECT_DOUBLE_EQ(vWorld.dZ, 4.0);
}


TEST(BasisConversionTests, ObliqueBasis)
{
    const SBasis3 sBasis{
        {2.0, 0.0, 0.0},
        {1.0, 1.0, 0.0},
        {0.0, 0.0, 3.0}
    };

    const SVector3 vLocal{ 1.0, 3.0, 2.0 };

    const SVector3 vWorld = fromBasis(sBasis, vLocal);

    EXPECT_DOUBLE_EQ(vWorld.dX, 5.0);
    EXPECT_DOUBLE_EQ(vWorld.dY, 3.0);
    EXPECT_DOUBLE_EQ(vWorld.dZ, 6.0);
}


TEST(BasisConversionTests, RoundTrip)
{
    const SBasis3 sBasis{
        {2.0, 0.0, 0.0},
        {1.0, 1.0, 0.0},
        {0.0, 0.0, 3.0}
    };

    const SVector3 vLocal{ 1.0, 3.0, 2.0 };

    const SVector3 vWorld = fromBasis(sBasis, vLocal);

    SVector3 vResult{};

    ASSERT_TRUE(tryToBasis(sBasis, vWorld, vResult));

    EXPECT_NEAR(vResult.dX, vLocal.dX, 1e-12);
    EXPECT_NEAR(vResult.dY, vLocal.dY, 1e-12);
    EXPECT_NEAR(vResult.dZ, vLocal.dZ, 1e-12);
}


TEST(BasisConversionTests, RejectDependentBasis)
{
    const SBasis3 sBasis{
        {1.0, 0.0, 0.0},
        {2.0, 0.0, 0.0},
        {0.0, 0.0, 1.0}
    };

    const SVector3 vWorld{ 1.0, 2.0, 3.0 };

    SVector3 vResult{ 7.0, 8.0, 9.0 };

    EXPECT_FALSE(tryToBasis(sBasis, vWorld, vResult));

    EXPECT_DOUBLE_EQ(vResult.dX, 7.0);
    EXPECT_DOUBLE_EQ(vResult.dY, 8.0);
    EXPECT_DOUBLE_EQ(vResult.dZ, 9.0);
}


TEST(BasisConversionTests, RejectNonFiniteInput)
{
    const double dNaN =
        std::numeric_limits<double>::quiet_NaN();

    const SBasis3 sBasis{};

    const SVector3 vWorld{ dNaN, 1.0, 2.0 };

    SVector3 vResult{ 7.0, 8.0, 9.0 };

    EXPECT_FALSE(
        tryToBasis(sBasis, vWorld, vResult));

    EXPECT_DOUBLE_EQ(vResult.dX, 7.0);
    EXPECT_DOUBLE_EQ(vResult.dY, 8.0);
    EXPECT_DOUBLE_EQ(vResult.dZ, 9.0);
}


TEST(BasisConversionTests, InPlaceConversion)
{
    const SBasis3 sBasis{
        {0.0, 1.0, 0.0},
        {-1.0, 0.0, 0.0},
        {0.0, 0.0, 1.0}
    };

    SVector3 vValue{ -3.0, 2.0, 4.0 };

    ASSERT_TRUE(
        tryToBasis(sBasis, vValue, vValue));

    EXPECT_NEAR(vValue.dX, 2.0, 1e-12);
    EXPECT_NEAR(vValue.dY, 3.0, 1e-12);
    EXPECT_NEAR(vValue.dZ, 4.0, 1e-12);
}


// ==================================================
// Orthonormal basis validation
// ==================================================

TEST(OrthonormalBasisTests, IdentityBasis)
{
    EXPECT_TRUE(isOrthonormal(SBasis3{}));
}


TEST(OrthonormalBasisTests, ScaledAxes)
{
    const SBasis3 sBasis{
        {2.0, 0.0, 0.0},
        {0.0, 0.5, 0.0},
        {0.0, 0.0, 1.0}
    };

    EXPECT_FALSE(isOrthonormal(sBasis));
}


TEST(OrthonormalBasisTests, NonOrthogonalAxes)
{
    const SBasis3 sBasis{
        {1.0, 0.0, 0.0},
        {1.0, 0.0, 0.0},
        {0.0, 0.0, 1.0}
    };

    EXPECT_FALSE(isOrthonormal(sBasis));
}


TEST(OrthonormalBasisTests, LeftHandedBasis)
{
    const SBasis3 sBasis{
        {1.0, 0.0, 0.0},
        {0.0, 1.0, 0.0},
        {0.0, 0.0, -1.0}
    };

    EXPECT_TRUE(isOrthonormal(sBasis));

    EXPECT_DOUBLE_EQ(
        scalarTripleProduct(
            sBasis.vX,
            sBasis.vY,
            sBasis.vZ),
        -1.0);
}


// ==================================================
// Modified Gram-Schmidt
// ==================================================

TEST(GramSchmidtTests, OrdinaryBasis)
{
    const SBasis3 sInput{
        {1.0, 1.0, 0.0},
        {0.0, 1.0, 0.0},
        {1.0, 1.0, 2.0}
    };

    SBasis3 sResult{};

    ASSERT_TRUE(
        tryOrthonormalize(sInput, sResult));

    const double dValue = 1.0 / std::sqrt(2.0);

    EXPECT_NEAR(sResult.vX.dX, dValue, 1e-12);
    EXPECT_NEAR(sResult.vX.dY, dValue, 1e-12);
    EXPECT_NEAR(sResult.vX.dZ, 0.0, 1e-12);

    EXPECT_NEAR(sResult.vY.dX, -dValue, 1e-12);
    EXPECT_NEAR(sResult.vY.dY, dValue, 1e-12);
    EXPECT_NEAR(sResult.vY.dZ, 0.0, 1e-12);

    EXPECT_NEAR(sResult.vZ.dX, 0.0, 1e-12);
    EXPECT_NEAR(sResult.vZ.dY, 0.0, 1e-12);
    EXPECT_NEAR(sResult.vZ.dZ, 1.0, 1e-12);

    EXPECT_TRUE(isOrthonormal(sResult));
}


TEST(GramSchmidtTests, RejectDependentVectors)
{
    const SBasis3 sInput{
        {1.0, 0.0, 0.0},
        {0.0, 1.0, 0.0},
        {1.0, 1.0, 0.0}
    };

    SBasis3 sResult{};

    EXPECT_FALSE(
        tryOrthonormalize(sInput, sResult));
}


TEST(GramSchmidtTests, RejectNearlyDependentVectors)
{
    const SBasis3 sInput{
        {1.0, 0.0, 0.0},
        {1.0, 1e-14, 0.0},
        {0.0, 0.0, 1.0}
    };

    SBasis3 sResult{};

    EXPECT_FALSE(
        tryOrthonormalize(sInput, sResult));
}


TEST(GramSchmidtTests, ExtremeAxisLengths)
{
    const SBasis3 sInput{
        {1e200, 0.0, 0.0},
        {0.0, 1e-200, 0.0},
        {0.0, 0.0, 1.0}
    };

    SBasis3 sResult{};

    ASSERT_TRUE(
        tryOrthonormalize(sInput, sResult));

    EXPECT_TRUE(isOrthonormal(sResult));

    EXPECT_DOUBLE_EQ(sResult.vX.dX, 1.0);
    EXPECT_DOUBLE_EQ(sResult.vY.dY, 1.0);
    EXPECT_DOUBLE_EQ(sResult.vZ.dZ, 1.0);
}


TEST(GramSchmidtTests, PreserveOrientation)
{
    const SBasis3 sInput{
        {2.0, 0.0, 0.0},
        {1.0, 3.0, 0.0},
        {0.0, 0.0, -4.0}
    };

    SBasis3 sResult{};

    ASSERT_TRUE(
        tryOrthonormalize(sInput, sResult));

    EXPECT_TRUE(isOrthonormal(sResult));

    EXPECT_NEAR(
        scalarTripleProduct(
            sResult.vX,
            sResult.vY,
            sResult.vZ),
        -1.0,
        1e-12);
}


TEST(GramSchmidtTests, PreserveOutputOnFailure)
{
    const SBasis3 sInput{
        {0.0, 0.0, 0.0},
        {0.0, 1.0, 0.0},
        {0.0, 0.0, 1.0}
    };

    SBasis3 sResult{
        {2.0, 3.0, 4.0},
        {5.0, 6.0, 7.0},
        {8.0, 9.0, 10.0}
    };

    EXPECT_FALSE(
        tryOrthonormalize(sInput, sResult));

    EXPECT_DOUBLE_EQ(sResult.vX.dX, 2.0);
    EXPECT_DOUBLE_EQ(sResult.vX.dY, 3.0);
    EXPECT_DOUBLE_EQ(sResult.vX.dZ, 4.0);

    EXPECT_DOUBLE_EQ(sResult.vY.dX, 5.0);
    EXPECT_DOUBLE_EQ(sResult.vY.dY, 6.0);
    EXPECT_DOUBLE_EQ(sResult.vY.dZ, 7.0);

    EXPECT_DOUBLE_EQ(sResult.vZ.dX, 8.0);
    EXPECT_DOUBLE_EQ(sResult.vZ.dY, 9.0);
    EXPECT_DOUBLE_EQ(sResult.vZ.dZ, 10.0);
}


TEST(GramSchmidtTests, InPlaceOperation)
{
    SBasis3 sBasis{
        {1.0, 1.0, 0.0},
        {0.0, 1.0, 0.0},
        {1.0, 1.0, 2.0}
    };

    ASSERT_TRUE(
        tryOrthonormalize(sBasis, sBasis));

    EXPECT_TRUE(isOrthonormal(sBasis));
}