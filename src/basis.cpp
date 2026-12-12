#include "fortrend/math/basis.h"
#include <cmath>

namespace fortrend::math
{

    SVector3 fromBasis(const SBasis3& sBasis, const SVector3& vLocal) noexcept
    {
        return vLocal.dX * sBasis.vX + vLocal.dY * sBasis.vY + vLocal.dZ * sBasis.vZ;
    }

    bool tryToBasis(const SBasis3& sBasis, const SVector3& vWorld, SVector3& vResult, double dMinAbsDet) noexcept
    {
        // 1. Проверяем валидность входных данных (отсекаем NaN и inf).
        if (!std::isfinite(sBasis.vX.dX) || !std::isfinite(sBasis.vX.dY) || !std::isfinite(sBasis.vX.dZ) ||
            !std::isfinite(sBasis.vY.dX) || !std::isfinite(sBasis.vY.dY) || !std::isfinite(sBasis.vY.dZ) ||
            !std::isfinite(sBasis.vZ.dX) || !std::isfinite(sBasis.vZ.dY) || !std::isfinite(sBasis.vZ.dZ) ||
            !std::isfinite(vWorld.dX) || !std::isfinite(vWorld.dY) || !std::isfinite(vWorld.dZ) ||
            !std::isfinite(dMinAbsDet) || dMinAbsDet < 0.0)
        {
            return false;
        }

        // 2. Вычисляем перпендикуляры к каждой паре осей базиса.
        const SVector3 vCrossYZ = cross(sBasis.vY, sBasis.vZ);
        const SVector3 vCrossZX = cross(sBasis.vZ, sBasis.vX);
        const SVector3 vCrossXY = cross(sBasis.vX, sBasis.vY);

        // 3. Считаем определитель базиса (смешанное произведение трёх осей).
        // Геометрически это объём параллелепипеда со знаком, построенного на осях.
        const double dDet = dot(sBasis.vX, vCrossYZ);

        // Если объём слишком близок к нулю — оси лежат в одной плоскости (базис вырожден).
        if (!std::isfinite(dDet) || std::abs(dDet) <= dMinAbsDet)
        {
            return false;
        }

        // 4. Находим локальные координаты (правило Крамера).
        const double dInvDet = 1.0 / dDet;
        const SVector3 vLocal{
            dot(vWorld, vCrossYZ) * dInvDet,
            dot(vWorld, vCrossZX) * dInvDet,
            dot(vWorld, vCrossXY) * dInvDet
        };

        if (!std::isfinite(vLocal.dX) || !std::isfinite(vLocal.dY) || !std::isfinite(vLocal.dZ))
        {
            return false;
        }

        vResult = vLocal;
        return true;
    }

    bool isOrthonormal(const SBasis3& sBasis, double dTolerance) noexcept
    {
        // 1. Проверяем корректность допуска и отсутствие NaN/Inf во всех компонентах базиса.
        if (!std::isfinite(dTolerance) || dTolerance < 0.0 ||
            !std::isfinite(sBasis.vX.dX) || !std::isfinite(sBasis.vX.dY) || !std::isfinite(sBasis.vX.dZ) ||
            !std::isfinite(sBasis.vY.dX) || !std::isfinite(sBasis.vY.dY) || !std::isfinite(sBasis.vY.dZ) ||
            !std::isfinite(sBasis.vZ.dX) || !std::isfinite(sBasis.vZ.dY) || !std::isfinite(sBasis.vZ.dZ))
        {
            return false;
        }

        // 2. Проверяем нормированность (квадрат длины каждой оси должен быть равен 1.0).
        // Используем dot(v, v) вместо length(v), чтобы избежать лишних вызовов std::sqrt.
        const double dLenSqX = dot(sBasis.vX, sBasis.vX);
        const double dLenSqY = dot(sBasis.vY, sBasis.vY);
        const double dLenSqZ = dot(sBasis.vZ, sBasis.vZ);

        if (std::abs(dLenSqX - 1.0) > dTolerance ||
            std::abs(dLenSqY - 1.0) > dTolerance ||
            std::abs(dLenSqZ - 1.0) > dTolerance)
        {
            return false;
        }

        // 3. Проверяем ортогональность (скалярное произведение любых двух разных осей равно 0.0).
        const double dDotXY = dot(sBasis.vX, sBasis.vY);
        const double dDotYZ = dot(sBasis.vY, sBasis.vZ);
        const double dDotZX = dot(sBasis.vZ, sBasis.vX);

        if (std::abs(dDotXY) > dTolerance ||
            std::abs(dDotYZ) > dTolerance ||
            std::abs(dDotZX) > dTolerance)
        {
            return false;
        }

        return true;

    }

    bool tryOrthonormalize(
        const SBasis3& sInput,
        SBasis3& sResult,
        double dMinResidual) noexcept
    {
        // 1. Проверка параметра допуска.
        if (!std::isfinite(dMinResidual) || dMinResidual < 0.0)
        {
            return false;
        }

        // 2. Сначала нормализуем все исходные оси.
        // Это выравнивает масштаб векторов и отсекает NaN, inf и нулевые оси.
        SVector3 vU1{};
        SVector3 vU2{};
        SVector3 vU3{};

        if (!tryNormalize(sInput.vX, vU1) ||
            !tryNormalize(sInput.vY, vU2) ||
            !tryNormalize(sInput.vZ, vU3))
        {
            return false;
        }

        // 3. Первая ортонормированная ось готова.
        const SVector3 vE1 = vU1;

        // 4. Вторая ось: удаляем проекцию на vE1 (так как vE1 единичный, деление не нужно).
        const SVector3 vW2 = vU2 - dot(vU2, vE1) * vE1;

        if (length(vW2) <= dMinResidual)
        {
            return false; // Оси vX и vY практически коллинеарны.
        }

        SVector3 vE2{};
        if (!tryNormalize(vW2, vE2))
        {
            return false;
        }

        // 5. Третья ось (Modified Gram-Schmidt): последовательно вычитаем проекции
        // из промежуточного вектора vW3, обновляя его на каждом шаге.
        SVector3 vW3 = vU3 - dot(vU3, vE1) * vE1;
        vW3 = vW3 - dot(vW3, vE2) * vE2;

        if (length(vW3) <= dMinResidual)
        {
            return false; // Третья ось лежит в плоскости первых двух (базис вырожден).
        }

        SVector3 vE3{};
        if (!tryNormalize(vW3, vE3))
        {
            return false;
        }

        // 6. Проверяем качество итогового базиса перед записью в выходной параметр.
        const SBasis3 sCandidate{ vE1, vE2, vE3 };
        if (!isOrthonormal(sCandidate))
        {
            return false;
        }

        sResult = sCandidate;
        return true;
    }

}