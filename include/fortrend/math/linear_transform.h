#pragma once

#include "matrix.h"
#include <cmath>

namespace fortrend::math
{

    template<std::size_t N>
    constexpr SMatrix<N> fromBasisImages(const std::array<TVector<N>, N>& aImages)
    {
        SMatrix<N> mResult{};

        for (std::size_t j = 0; j < N; ++j)
        {
            for (std::size_t i = 0; i < N; ++i)
            {
                mResult.at(i, j) = aImages[j][i];
            }
        }

        return mResult;
    }

    inline SMatrix<2> makeRotation2D(double dRadians)
    {
        const double dC = std::cos(dRadians);
        const double dS = std::sin(dRadians);

        return 
            fromBasisImages<2>({
                TVector<2>{dC, dS},
                TVector<2>{-dS, dC}
            });
    }

    constexpr SMatrix<2> makeScale2D(double dSx, double dSy)
    {
        return 
            fromBasisImages<2>(
                {TVector<2>{dSx, 0.0}, 
                TVector<2>{0.0, dSy}}
            );
    }

    constexpr SMatrix<2> makeShearX2D(double dK)
    {
        return 
            fromBasisImages<2>({
                TVector<2>{1.0, 0.0},
                TVector<2>{dK, 1.0}
            });
    }

} // namespace fortrend::math