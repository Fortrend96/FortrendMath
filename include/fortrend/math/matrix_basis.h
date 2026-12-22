#pragma once

#include <fortrend/math/matrix_inverse.h>

#include <array>
#include <cmath>
#include <cstddef>

namespace fortrend::math
{

    template<std::size_t N>
    [[nodiscard]] bool tryChangeBasis(
        const SMatrix<N>& mSourceBasis,
        const SMatrix<N>& mTargetBasis,
        double dTolerance,
        SMatrix<N>& mResult) noexcept
    {
        SMatrix<N> mInverseSource{};
        SMatrix<N> mInverseTarget{};

        // Both matrices must represent valid bases.
        if (!tryInverse(
            mSourceBasis,
            dTolerance,
            mInverseSource) ||
            !tryInverse(
                mTargetBasis,
                dTolerance,
                mInverseTarget))
        {
            return false;
        }

        const SMatrix<N> mCandidate =
            mInverseTarget * mSourceBasis;

        for (double dValue : mCandidate.aValues)
        {
            if (!std::isfinite(dValue))
            {
                return false;
            }
        }

        mResult = mCandidate;

        return true;
    }


    template<std::size_t N>
    [[nodiscard]] bool tryExpressOperator(
        const SMatrix<N>& mOperator,
        const SMatrix<N>& mBasis,
        double dTolerance,
        SMatrix<N>& mResult) noexcept
    {
        SMatrix<N> mInverseBasis{};

        if (!tryInverse(
            mBasis,
            dTolerance,
            mInverseBasis))
        {
            return false;
        }

        const SMatrix<N> mCandidate =
            mInverseBasis * mOperator * mBasis;

        for (double dValue : mCandidate.aValues)
        {
            if (!std::isfinite(dValue))
            {
                return false;
            }
        }

        mResult = mCandidate;

        return true;
    }


    template<std::size_t N>
    [[nodiscard]] constexpr std::array<double, N* N>
        toColumnMajor(const SMatrix<N>& mMatrix) noexcept
    {
        std::array<double, N* N> aResult{};

        for (std::size_t i = 0; i < N; ++i)
        {
            for (std::size_t j = 0; j < N; ++j)
            {
                aResult[j * N + i] =
                    mMatrix.at(i, j);
            }
        }

        return aResult;
    }


    template<std::size_t N>
    [[nodiscard]] constexpr SMatrix<N> fromColumnMajor(
        const std::array<double, N* N>& aValues) noexcept
    {
        SMatrix<N> mResult{};

        for (std::size_t i = 0; i < N; ++i)
        {
            for (std::size_t j = 0; j < N; ++j)
            {
                mResult.at(i, j) =
                    aValues[j * N + i];
            }
        }

        return mResult;
    }

} // namespace fortrend::math