#pragma once

#include <memory>
#include <vector>
#include <cstdint>
#include <string>

#include "core/fractal/Fractal.h"
#include "gui/ControlPanel.h"
#include "utils/Config.h"

struct GLFWwindow;

namespace ars::render {
class Renderer;
class Window;
}

namespace ars::gui {

class Viewport;

/**
 * @brief Главное окно приложения, управляющее контекстом ImGui и отрисовкой кадров.
 */
class MainWindow {
public:
    explicit MainWindow(render::Window& window);
    ~MainWindow();

    bool init(const utils::ConfigData& config, const std::string& configPath);
    void runFrame(float deltaTime);

    const core::fractal::FractalParams& params() const { return params_; }
    void setParams(const core::fractal::FractalParams& params) { params_ = params; }

    // стартовая камера по типу текущих параметров (пейзаж/побережье)
    void applyDefaultCamera();

    /// @brief Сформировать снимок сцены и прочитать его из буфера кадра.
    /// При неудаче чтения повторяет попытку с масштабами 75, 50 и 33 % после 100 %.
    /// @param[out] pixels Пиксели снимка в формате RGBA8, начиная с верхней строки.
    /// @param[out] width Фактическая ширина снимка в пикселях при успехе.
    /// @param[out] height Фактическая высота снимка в пикселях при успехе.
    /// @return `false`, если рендерер отсутствует или ни одна попытка чтения не удалась.
    bool renderScreenshot(std::vector<std::uint8_t>& pixels,
                          int& width, int& height);

    /// Сформировать снимок через renderScreenshot() и записать PNG в рабочий каталог.
    void saveScreenshot();

private:
    void saveConfig();
    void handleInput(float deltaTime);

    render::Window* window_ = nullptr;
    std::unique_ptr<render::Renderer> renderer_;
    std::unique_ptr<Viewport> viewport_;
    std::unique_ptr<ControlPanel> controlPanel_;
    core::fractal::FractalParams params_{};
    float renderScale_ = 1.0f;

    // флаги инициализации бэкендов ImGui: Shutdown вызываем только для тех,
    // что реально поднялись (иначе assert/UB в деструкторе).
    bool glfwInited_ = false;
    bool gl3Inited_ = false;

    // настройки адаптивного разрешения (редактируются на вкладке «Рендер»)
    AdaptiveSettings adaptive_;

    // При взаимодействии и фоновой анимации масштаб подстраивается под время кадра.
    // В остальных случаях используется масштаб, заданный пользователем.
    uint64_t lastCameraRev_ = 0;
    core::fractal::FractalParams lastParams_{};
    float motionScale_ = 0.0f;  // 0 = не инициализирован (сброшен в статике)
    double startTime_ = 0.0;  // начало отсчёта времени сцены (для uTime)
    float frameMs_ = 0.0f;  // EMA чистого времени рендера FBO (без vsync)

    std::string configPath_;
};

} // namespace ars::gui