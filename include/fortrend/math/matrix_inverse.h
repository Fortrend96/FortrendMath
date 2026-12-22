#pragma once

#include "fortrend/math/matrix.h"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <utility>



namespace fortrend::math
{
    template<std::size_t N>
    [[nodiscard]] constexpr SMatrix<N> transpose(const SMatrix<N>& mMatrix) noexcept
    {
        SMatrix<N> mResult{};

        for (std::size_t nRow = 0; nRow < N; ++nRow)
        {
            for (std::size_t nColumn = 0; nColumn < N; ++nColumn)
            {
                mResult.at(nRow, nColumn) = mMatrix.at(nColumn, nRow);
            }
        }

        return mResult;
    }

    template<std::size_t N>
    [[nodiscard]] bool tryInverse(
        const SMatrix<N>& mMatrix,
        double dRelativeTolerance,
        SMatrix<N>& mResult
    ) noexcept
    {
        if (!std::isfinite(dRelativeTolerance) ||
            dRelativeTolerance < 0.0 ||
            dRelativeTolerance >= 1.0)
        {
            return false;
        }

        double dScale = 0.0;

        // Find the maximum absolute matrix element.
        for (const double dValue : mMatrix.aValues)
        {
            if (!std::isfinite(dValue))
            {
                return false;
            }

            dScale = std::max(dScale, std::abs(dValue));
        }

        if (dScale == 0.0)
        {
            return false;
        }

        SMatrix<N> mLeft = mMatrix;
        SMatrix<N> mRight = identityMatrix<N>();

        // Normalize the input matrix.
        for (double& dValue : mLeft.aValues)
        {
            dValue /= dScale;
        }

        for (std::size_t k = 0; k < N; ++k)
        {
            std::size_t nPivotRow = k;

            // Select the largest available pivot.
            for (std::size_t i = k + 1; i < N; ++i)
            {
                if (std::abs(mLeft.at(i, k)) > std::abs(mLeft.at(nPivotRow, k)))
                {
                    nPivotRow = i;
                }
            }

            if (std::abs(mLeft.at(nPivotRow, k)) <= dRelativeTolerance)
            {
                return false;
            }

            // Swap rows in both matrices.
            if (nPivotRow != k)
            {
                for (std::size_t j = 0; j < N; ++j)
                {
                    std::swap(mLeft.at(k, j), mLeft.at(nPivotRow, j));
                    std::swap(mRight.at(k, j), mRight.at(nPivotRow, j));
                }
            }

            const double dPivot = mLeft.at(k, k);

            // Normalize the pivot row.
            for (std::size_t j = 0; j < N; ++j)
            {
                mLeft.at(k, j) /= dPivot;
                mRight.at(k, j) /= dPivot;

                if (!std::isfinite(mLeft.at(k, j)) || !std::isfinite(mRight.at(k, j)))
                {
                    return false;
                }
            }

            // Eliminate the remaining column elements.
            for (std::size_t i = 0; i < N; ++i)
            {
                if (i == k)
                {
                    continue;
                }

                const double dFactor = mLeft.at(i, k);

                for (std::size_t j = 0; j < N; ++j)
                {
                    mLeft.at(i, j) -= dFactor * mLeft.at(k, j);

                    mRight.at(i, j) -= dFactor * mRight.at(k, j);

                    if (!std::isfinite(mLeft.at(i, j)) ||
                        !std::isfinite(mRight.at(i, j)))
                    {
                        return false;
                    }
                }

                mLeft.at(i, k) = 0.0;
            }
        }

        // Restore the original matrix scale.
        for (auto& dValue : mRight.aValues)
        {
            dValue /= dScale;

            if (!std::isfinite(dValue))
            {
                return false;
            }
        }

        mResult = mRight;

        return true;
    }

    template<std::size_t N>
    [[nodiscard]] bool isOrthogonal(const SMatrix<N>& mMatrix, double dTolerance) noexcept
    {
        if (!std::isfinite(dTolerance) ||
            dTolerance < 0.0 ||
            dTolerance >= 1.0)
        {
            return false;
        }

        const SMatrix<N> mProduct = transpose(mMatrix) * mMatrix;

        for (std::size_t i = 0; i < N; ++i)
        {
            for (std::size_t j = 0; j < N; ++j)
            {
                const double dExpected = i == j ? 1.0 : 0.0;

                const double dValue = mProduct.at(i, j);

                if (!std::isfinite(dValue) || std::abs(dValue - dExpected) > dTolerance)
                {
                    return false;
                }
            }
        }

        return true;
    }

    [[nodiscard]] inline bool tryInverseAffine(
        const SMatrix4& mMatrix,
        double dRelativeTolerance,
        SMatrix4& mResult
    ) noexcept
    {
        for (const double dValue : mMatrix.aValues)
        {
            if (!std::isfinite(dValue))
            {
                return false;
            }
        }

        // Require canonical affine form.
        if (mMatrix.at(3, 0) != 0.0 ||
            mMatrix.at(3, 1) != 0.0 ||
            mMatrix.at(3, 2) != 0.0 ||
            mMatrix.at(3, 3) != 1.0)
        {
            return false;
        }

        SMatrix3 mLinear{};

        for (std::size_t i = 0; i < 3; ++i)
        {
            for (std::size_t j = 0; j < 3; ++j)
            {
                mLinear.at(i, j) = mMatrix.at(i, j);
            }
        }

        SMatrix3 mInverseLinear{};

        if (!tryInverse( mLinear, dRelativeTolerance, mInverseLinear))
        {
            return false;
        }

        const std::array<double, 3> aTranslation
        {
            mMatrix.at(0, 3),
            mMatrix.at(1, 3),
            mMatrix.at(2, 3)
        };

        const auto aInverseTranslation = mInverseLinear * aTranslation;

        SMatrix4 mCandidate = identityMatrix<4>();

        for (std::size_t i = 0; i < 3; ++i)
        {
            if (!std::isfinite(aInverseTranslation[i]))
            {
                return false;
            }

            mCandidate.at(i, 3) = -aInverseTranslation[i];

            for (std::size_t j = 0; j < 3; ++j)
            {
                mCandidate.at(i, j) = mInverseLinear.at(i, j);
            }
        }

        mResult = mCandidate;

        return true;
    }

    [[nodiscard]] inline bool tryNormalMatrix(
        const SMatrix3& mLinear,
        double dRelativeTolerance,
        SMatrix3& mResult
    ) noexcept
    {
        SMatrix3 mInverse{};

        if (!tryInverse(mLinear,dRelativeTolerance,mInverse))
        {
            return false;
        }

        mResult = transpose(mInverse);

        return true;
    }



}