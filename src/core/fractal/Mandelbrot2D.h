#pragma once

#include "core/fractal/Fractal.h"
#include "core/math/Complex.h"

namespace ars::core::fractal {

/**
 * @brief Плоский фрактал Мандельброта (2D).
 */
class Mandelbrot2D final : public Fractal {
public:
    Mandelbrot2D() {
        params_.type = FractalType::Mandelbrot2D;
        params_.iterations = 255;
    }

    /// @brief Найти первую итерацию, на которой орбита Мандельброта выходит за заданный радиус.
    /// @param c Точка комплексной плоскости.
    /// @param maxIter Предельное число итераций.
    /// @param escapeRadius Радиус выхода.
    /// @return Индекс итерации с нуля либо `maxIter`, если выхода не произошло.
    static int escapeTime(const math::Complex& c, int maxIter = 255, double escapeRadius = 2.0);

    /// @brief Вычислить сглаженное время выхода для непрерывного градиента.
    /// @param c Точка комплексной плоскости.
    /// @param maxIter Предельное число итераций.
    /// @param escapeRadius Радиус выхода, больше единицы для определения логарифма.
    /// @return Дробное время выхода либо `maxIter`, если выхода не произошло.
    static double smoothEscapeTime(const math::Complex& c, int maxIter = 255,
                                   double escapeRadius = 2.0);

    FractalType type() const noexcept override { return FractalType::Mandelbrot2D; }

protected:
    FractalParams sanitize(const FractalParams& p) const override;
};

} // namespace ars::core::fractal