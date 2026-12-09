#include <QOpenGLContext>
#include <QOpenGLFunctions>
#include <QOpenGLShaderProgram>
#include <vector>
#include "renderer/RenderTrigSet.h"
#include "model/ImplicitFunctionSet.h"


template<size_t Dim>
void RenderTrigSet<Dim>::initializeGLResources()
{

    gl = QOpenGLContext::currentContext()->extraFunctions();
    gl->initializeOpenGLFunctions();


    if (!m_program.isLinked())
    {
        const char* vs =
            "#version 120\n"
            "uniform mat4 u_view;\n"
            "uniform mat4 u_projection;\n"
            "uniform vec3 u_center;\n"
            "attribute vec3 a_position;\n"
            "void main()\n"
            "{\n"
            "    vec3 worldPos = u_center + a_position;\n"
            "    gl_Position = u_projection * u_view * vec4(worldPos, 1.0);\n"
            "}\n";

        const char* fs =
            "#version 120\n"
            "uniform vec3 u_color;\n"
            "void main()\n"
            "{\n"
            "    gl_FragColor = vec4(u_color, 1.0);\n"
            "}\n";


        bool flag0 = m_program.addShaderFromSourceCode(QOpenGLShader::Vertex, vs);
        bool flag1 = m_program.addShaderFromSourceCode(QOpenGLShader::Fragment, fs);
        bool flag2 = m_program.link();

        assert(flag0 && flag1 && flag2);
    }
	std::vector<Vec<Dim, float>> flattenedVertices;
	std::vector<Vec<Dim, int>> flattenedIndices;

	for (const auto& faceVertices : m_vertices)
		for (const auto& vertex : faceVertices)
			flattenedVertices.push_back(vertex);
	for (const auto& faceIndices : m_indices)
		for (const auto& index : faceIndices)
			flattenedIndices.push_back(index);

    gl->glGenBuffers(1, &m_vbo);
    gl->glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
    gl->glBufferData(GL_ARRAY_BUFFER, flattenedVertices.size() * sizeof(float), flattenedVertices.data(), GL_STATIC_DRAW);

    gl->glGenBuffers(1, &m_ebo);
    gl->glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_ebo);
    gl->glBufferData(GL_ELEMENT_ARRAY_BUFFER, flattenedIndices.size() * sizeof(uint32_t), flattenedIndices.data(), GL_STATIC_DRAW);

    m_indexCount = static_cast<int>(flattenedIndices.size());


    m_initialized = true;
}

template<size_t Dim>
void RenderTrigSet<Dim>::render(const ndv::RenderContext& context)
{
    gl = QOpenGLContext::currentContext()->extraFunctions();
    gl->initializeOpenGLFunctions();

    if (!m_initialized)
        initializeGLResources();

    assert(m_program.bind());



    // Camera
    m_program.setUniformValue("u_cameraPos", context.cameraPosition);
    m_program.setUniformValue("u_lightDir", context.lightningDirection);
    m_program.setUniformValue("u_view", context.view);
    m_program.setUniformValue("u_invView", context.view.inverted());
    m_program.setUniformValue("u_projection", context.projection);
    m_program.setUniformValue("u_invProjection", context.projection.inverted());
    m_program.setUniformValue("u_viewProjection", context.projection * context.view);

    // Parameters
    m_program.setUniformValue("u_maxDistance", 100.0f);
    m_program.setUniformValue("u_maxSteps", 128);
    m_program.setUniformValue("u_epsilon", 0.001f);

    // Draw primitives
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);
    glDepthMask(GL_TRUE);
    glDisable(GL_CULL_FACE);


    gl->glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
    gl->glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, nullptr);

    gl->glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_ebo);
    gl->glDrawElements(GL_TRIANGLES, m_indexCount, GL_UNSIGNED_INT, nullptr);

    m_program.release();
}


template<size_t Dim>
RenderTrigSet<Dim>::~RenderTrigSet()
{
    // OpenGL resources must be deleted with a compatible context current.
    if (QOpenGLContext::currentContext() && gl)
    {
        if (m_vbo)
            gl->glDeleteBuffers(1, &m_vbo);

        if (m_ebo)
            gl->glDeleteBuffers(1, &m_ebo);
    }
}

template class RenderTrigSet<2>;
template class RenderTrigSet<3>;
template class RenderTrigSet<4>;