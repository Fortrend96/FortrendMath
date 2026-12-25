#pragma once

#include "geometry.h"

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

    [[nodiscard]] bool tryMakeLineProjector(
        const SVector3& vDirection,
        SMatrix3& mResult) noexcept
    {
        // 1. Нормализуем вектор направления во временную переменную
        SVector3 vUnit{};
        if (!tryNormalize(vDirection, vUnit)) // или vDirection.tryNormalize(vUnit)
        {
            // 2. Обработка нулевого или невалидного (NaN/Inf) вектора:
            // mResult остаётся нетронутым
            return false;
        }

        // 3. Вычисляем компоненты внешнего произведения u * u^T
        const double xx = vUnit.dX * vUnit.dX;
        const double yy = vUnit.dY * vUnit.dY;
        const double zz = vUnit.dZ * vUnit.dZ;

        const double xy = vUnit.dX * vUnit.dY;
        const double xz = vUnit.dX * vUnit.dZ;
        const double yz = vUnit.dY * vUnit.dZ;

        // 4 & 5. Заполняем матрицу и записываем в mResult только при успехе.
        // Внимание: так как матрица P симметрична (P^T = P), порядок хранения 
        // (row-major или column-major) не влияет на итоговые значения элементов!
        SMatrix3 mTemp{};

        mTemp.at(0,0) = xx;  mTemp.at(0, 1) = xy;  mTemp.at(0,2) = xz;
        mTemp.at(1,0) = xy;  mTemp.at(1, 1) = yy;  mTemp.at(1,2) = yz;
        mTemp.at(2,0) = xz;  mTemp.at(2, 1) = yz;  mTemp.at(2,2) = zz;

        mResult = mTemp;
        return true;
    }

    [[nodiscard]] bool tryMakePlaneProjector(
        const SVector3& vNormal,
        SMatrix3& mResult) noexcept
    {
        // 1. Вычисляем матрицу проекции на вектор нормали во временную переменную.
        // Если нормаль нулевая или некорректная, возвращаем false, не меняя mResult.
        SMatrix3 mNormalProjector{};
        if (!tryMakeLineProjector(vNormal, mNormalProjector))
        {
            return false;
        }

        // 2. Получаем единичную матрицу 3x3 и вычитаем матрицу проекции на нормаль.
        // Если для SMatrix3 перегружен оператор вычитания (operator-), достаточно одной строки:
        SMatrix3 mIdentity = identityMatrix<3>();
        for (int i = 0; i < 3; ++i)
        {
            for (int j = 0; j < 3; ++j)
            {
                mIdentity.at(i,j) -= mNormalProjector.at(i,j);
            }
        }
        mResult = mIdentity;

        return true;
    }

    bool [[nodiscard]] tryIntersectRayPlane(
        const SPoint3& ptRayOrigin,
        const SVector3& vRayDirection,
        const SPoint3& ptPlaneOrigin,
        const SVector3& vNormal,
        SPoint3& ptResult,
        double& dDistance,
        double dParallelTolerance) noexcept
    {
        if (!std::isfinite(dParallelTolerance)
            || dParallelTolerance < 0.0
            || dParallelTolerance >= 1.0)
        {
            return false;
        }

        SVector3 vUnitRay{};
        SVector3 vUnitNormal{};

        if (!tryNormalize(vRayDirection, vUnitRay) || !tryNormalize(vNormal, vUnitNormal))
        {
            return false;
        }

        const double dDenominator = dot(vUnitNormal, vUnitRay);

        if (std::abs(dDenominator) <= dParallelTolerance)
        {
            return false;
        }

        const double dT =  dot(vUnitNormal, ptPlaneOrigin - ptRayOrigin) / dDenominator;

        if (!std::isfinite(dT) || dT < 0.0)
        {
            return false;
        }

        const SPoint3 ptCandidate = ptRayOrigin + vUnitRay * dT;

        if (!std::isfinite(ptCandidate.dX)
            || !std::isfinite(ptCandidate.dY)
            || !std::isfinite(ptCandidate.dZ))
        {
            return false;
        }

        ptResult = ptCandidate;
        dDistance = dT;

        return true;
    }

}