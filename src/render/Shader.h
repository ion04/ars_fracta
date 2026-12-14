#pragma once

#include <map>
#include <string>

#include <glad/glad.h>
#include <glm/glm.hpp>

namespace ars::render {

/**
 * @brief Загрузка, компиляция и использование OpenGL-шейдеров.
 */
class Shader {
public:
    Shader() = default;
    ~Shader();
    Shader(const Shader&) = delete;
    Shader& operator=(const Shader&) = delete;
    Shader(Shader&& o) noexcept;
    Shader& operator=(Shader&& o) noexcept;

    /// @brief Загрузить и скомпоновать шейдерную программу с раскрытием включений фрагментного шейдера.
    /// @pre В вызывающем потоке активен контекст OpenGL.
    /// @param vertexPath Путь к вершинному шейдеру.
    /// @param fragmentPath Путь к фрагментному шейдеру.
    /// @return `true` после успешной компоновки. При ошибке чтения, компиляции
    /// или компоновки возвращает `false`. Прежняя программа удаляется до загрузки.
    bool loadFromFiles(const std::string& vertexPath, const std::string& fragmentPath);
    void use() const;

    GLuint id() const { return program_; }

    void setInt(const std::string& name, int value) const;
    void setFloat(const std::string& name, float value) const;
    void setVec2(const std::string& name, const glm::vec2& value) const;
    void setVec3(const std::string& name, const glm::vec3& value) const;

    /// Bind a uniform block to a binding point (call after program is linked).
    void bindUniformBlock(const std::string& blockName, GLuint bindingPoint) const;

    /// Update a uniform buffer object with raw data (must be std140 layout).
    void setUniformBuffer(GLuint buffer, const void* data, GLsizeiptr size) const;

private:
    GLuint program_ = 0;
    mutable std::map<std::string, GLint> locations_;

    static std::string readFile(const std::string& path);
    static GLuint compileShader(GLenum type, const std::string& source,
                                const std::string& name);
    GLint location(const std::string& name) const;
};

} // namespace ars::render