#pragma once

#include "fortrend/math/matrix.h"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <utility>

namespace fortrend::math
{
    [[nodiscard]] constexpr double determinant(const SMatrix2& mA) noexcept
    {
        return mA.at(0, 0) * mA.at(1, 1) - 
                mA.at(0, 1) * mA.at(1, 0);
    }

    [[nodiscard]] constexpr double determinant(const SMatrix3& mA) noexcept
    {
        return
            mA.at(0, 0) *
            (mA.at(1, 1) * mA.at(2, 2) - mA.at(1, 2) * mA.at(2, 1))

            - mA.at(0, 1) *
            (mA.at(1, 0) * mA.at(2, 2) - mA.at(1, 2) * mA.at(2, 0))

            + mA.at(0, 2) *
            (mA.at(1, 0) * mA.at(2, 1) - mA.at(1, 1) * mA.at(2, 0));
    }

    [[nodiscard]] constexpr double determinant(const SMatrix4& mA) noexcept
    {
        double dResult = 0.0;

        for (std::size_t nColumn = 0; nColumn < 4; ++nColumn)
        {
            SMatrix3 mMinor{};

            for (std::size_t nRow = 1; nRow < 4; ++nRow)
            {
                std::size_t nTarget = 0;

                for (std::size_t j = 0; j < 4; ++j)
                {
                    if (j != nColumn)
                    {
                        mMinor.at(nRow - 1, nTarget) = mA.at(nRow, j);
                        ++nTarget;
                    }
                }
            }

            const double dSign = nColumn % 2 == 0 ? 1.0 : -1.0;

            dResult += dSign * mA.at(0, nColumn) * determinant(mMinor);
        }

        return dResult;
    }

    template<std::size_t N>
    [[nodiscard]] bool tryEstimateRank(
        const SMatrix<N>& mA,
        double dRelativeTolerance,
        std::size_t& nResult
    ) noexcept
    {
        if (!std::isfinite(dRelativeTolerance) ||
            dRelativeTolerance < 0.0 ||
            dRelativeTolerance >= 1.0)
        {
            return false;
        }

        double dScale = 0.0;

        for (const double dValue : mA.aValues)
        {
            if (!std::isfinite(dValue))
            {
                return false;
            }

            dScale = std::max(dScale, std::abs(dValue));
        }

        if (dScale == 0.0)
        {
            nResult = 0;
            return true;
        }

        SMatrix<N> mWork = mA;

        for (double& dValue : mWork.aValues)
        {
            dValue /= dScale;
        }

        std::size_t nRank = 0;

        for (std::size_t nColumn = 0; nColumn < N && nRank < N; ++nColumn)
        {
            std::size_t nPivot = nRank;

            for (std::size_t nRow = nRank + 1; nRow < N; ++nRow)
            {
                if (std::abs(mWork.at(nRow, nColumn)) > std::abs(mWork.at(nPivot, nColumn)))
                {
                    nPivot = nRow;
                }
            }

            if (std::abs(mWork.at(nPivot, nColumn)) <= dRelativeTolerance)
            {
                continue;
            }

            for (std::size_t j = 0;j < N; ++j)
            {
                std::swap(mWork.at(nRank, j), mWork.at(nPivot, j));
            }

            for (std::size_t nRow = nRank + 1; nRow < N; ++nRow)
            {
                const double dFactor =
                    mWork.at(nRow, nColumn) / mWork.at(nRank, nColumn);

                mWork.at(nRow, nColumn) = 0.0;

                for (std::size_t j = nColumn + 1; j < N; ++j)
                {
                    mWork.at(nRow, j) -= dFactor * mWork.at(nRank, j);
                }
            }

            ++nRank;
        }

        nResult = nRank;

        return true;
    }

}