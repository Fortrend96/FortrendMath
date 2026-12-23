#pragma once

#include <array>
#include <cstddef>

namespace fortrend::math
{

    template<std::size_t N>
    using TVector = std::array<double, N>;

    template<std::size_t N>
    struct SMatrix
    {
        static_assert(N >= 2 && N <= 4);

        std::array<double, N* N> aValues{};

        [[nodiscard]] constexpr double& at(std::size_t nRow, std::size_t nColumn) noexcept
        {
            return aValues[nRow * N + nColumn];
        }

        [[nodiscard]] constexpr double at(std::size_t nRow, std::size_t nColumn) const noexcept
        {
            return aValues[nRow * N + nColumn];
        }
    };


    using SMatrix2 = SMatrix<2>;
    using SMatrix3 = SMatrix<3>;
    using SMatrix4 = SMatrix<4>;


    template<std::size_t N>
    [[nodiscard]] constexpr SMatrix<N> identityMatrix() noexcept
    {
        SMatrix<N> mResult{};

        for (std::size_t i = 0; i < N; ++i)
        {
            mResult.at(i, i) = 1.0;
        }

        return mResult;
    }


    template<std::size_t N>
    [[nodiscard]] constexpr SMatrix<N> operator*(
        const SMatrix<N>& mA,
        const SMatrix<N>& mB
    ) noexcept
    {
        SMatrix<N> mResult{};

        for (std::size_t nRow = 0; nRow < N; ++nRow)
        {
            for (std::size_t nColumn = 0; nColumn < N; ++nColumn)
            {
                for (std::size_t k = 0; k < N; ++k)
                {
                    mResult.at(nRow, nColumn) += mA.at(nRow, k) * mB.at(k, nColumn);
                }
            }
        }

        return mResult;
    }


    template<std::size_t N>
    [[nodiscard]] constexpr std::array<double, N> operator*(
        const SMatrix<N>& mMatrix,
        const std::array<double, N>& aVector
    ) noexcept
    {
        std::array<double, N> aResult{};

        for (std::size_t nRow = 0; nRow < N; ++nRow)
        {
            for (std::size_t k = 0; k < N; ++k)
            {
                aResult[nRow] += mMatrix.at(nRow, k) * aVector[k];
            }
        }

        return aResult;
    }

}