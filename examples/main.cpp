#include "fortrend/math/matrix_analysis.h"

#include <iostream>

using namespace fortrend::math;


template<std::size_t N>
void printAnalysis(
    const char* pszName,
    const SMatrix<N>& mMatrix,
    double dTolerance)
{
    std::size_t nRank = 0;

    std::cout << pszName
        << ": determinant = "
        << determinant(mMatrix);

    if (tryEstimateRank(
        mMatrix,
        dTolerance,
        nRank))
    {
        std::cout << ", estimated rank = "
            << nRank
            << '\n';
    }
    else
    {
        std::cout << ", invalid rank input\n";
    }
}


int main()
{
    const SMatrix3 mScale{ {
        2.0, 0.0, 0.0,
        0.0, 3.0, 0.0,
        0.0, 0.0, 4.0
    } };

    const SMatrix3 mReflection{ {
       -1.0, 0.0, 0.0,
        0.0, 1.0, 0.0,
        0.0, 0.0, 1.0
    } };

    const SMatrix3 mProjection{ {
        1.0, 0.0, 0.0,
        0.0, 1.0, 0.0,
        0.0, 0.0, 0.0
    } };

    const SMatrix3 mAlmostSingular{ {
        1.0, 0.0, 0.0,
        0.0, 1.0, 0.0,
        0.0, 0.0, 1e-14
    } };

    constexpr double dTolerance = 1e-12;

    printAnalysis(
        "Scale",
        mScale,
        dTolerance);

    printAnalysis(
        "Reflection",
        mReflection,
        dTolerance);

    printAnalysis(
        "Projection",
        mProjection,
        dTolerance);

    printAnalysis(
        "Near singular (1e-12)",
        mAlmostSingular,
        dTolerance);

    printAnalysis(
        "Near singular (1e-16)",
        mAlmostSingular,
        1e-16);

    return 0;
}