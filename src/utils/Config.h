#pragma once

#include <string>

#include "core/fractal/Fractal.h"

namespace ars::utils {

/**
 * @brief Данные конфигурации приложения (сохраняются/загружаются из config.json).
 */
struct ConfigData {
    int windowWidth = 1280;
    int windowHeight = 720;
    core::fractal::FractalParams fractal;
    bool darkTheme = true;
};

/**
 * @brief Загрузка / сохранение конфигурации и пресетов фракталов (JSON).
 */
class Config {
public:
    /// @brief Записать конфигурацию в JSON.
    /// @param filePath Путь к файлу конфигурации.
    /// @param data Настройки окна, сцены и темы.
    /// @return `false`, если файл не открылся или возникло исключение. Иначе `true`.
    static bool save(const std::string& filePath, const ConfigData& data);

    /// @brief Прочитать конфигурацию из JSON. Отсутствующие поля сохраняют прежние значения.
    /// @param filePath Путь к файлу конфигурации.
    /// @param[in,out] data Настройки, которые обновляются по мере чтения полей.
    /// @return `true` при успехе. При ошибке преобразования поля возвращает `false`,
    /// при этом часть настроек может быть уже обновлена.
    static bool load(const std::string& filePath, ConfigData& data);

    /// @brief Загрузить параметры сцены из пресета JSON.
    /// @param filePath Путь к файлу пресета.
    /// @param[out] out Параметры сцены. При ошибке значение сохраняется.
    /// @return `true` при успешной загрузке.
    static bool loadFractal(const std::string& filePath,
                            core::fractal::FractalParams& out);

    /// @brief Записать параметры сцены в пресет JSON.
    /// @param filePath Путь к файлу пресета.
    /// @param params Сохраняемые параметры сцены.
    /// @return `false`, если файл не открылся или возникло исключение. Иначе `true`.
    static bool saveFractal(const std::string& filePath,
                            const core::fractal::FractalParams& params);
};

} // namespace ars::utils