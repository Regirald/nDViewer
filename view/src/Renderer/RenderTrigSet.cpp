#include <QOpenGLContext>
#include <QOpenGLFunctions>
#include <QOpenGLShaderProgram>
#include <QVector3D>
#include <algorithm>
#include <vector>
#include "renderer/RenderTrigSet.h"
#include "model/ImplicitFunctionSet.h"
#include "model/PolytopeShaderBuilder.h"


template <size_t Dim>
void RenderTrigSet<Dim>::initializeGLResources()
{

    gl = QOpenGLContext::currentContext()->extraFunctions();
    gl->initializeOpenGLFunctions();


    if (!m_program.isLinked())
    {
        std::string vs = PolytopeShaderBuilder::buildVertexShader(PolytopeShaderBuilder::PolytopeShaderStyle::Face);
        std::string fs = PolytopeShaderBuilder::buildFragmentShader(PolytopeShaderBuilder::PolytopeShaderStyle::Face);


        bool flag0 = m_program.addShaderFromSourceCode(QOpenGLShader::Vertex, vs.c_str());
        bool flag1 = m_program.addShaderFromSourceCode(QOpenGLShader::Fragment, fs.c_str());
        bool flag2 = m_program.link();

        assert(flag0 && flag1 && flag2);
    }


    std::vector<float> flattenedVertices;
    auto pushVertex = [&flattenedVertices](const Point& position) 
        {
        for (size_t i = 0; i < Dim; ++i)
            flattenedVertices.push_back(position[i]);
        for (size_t i = Dim; i < 4; ++i)
            flattenedVertices.push_back(0.f);
        };

    for (int i = 0; i < m_indices.size(); ++i)
    {

        const Point first = m_vertices[m_indices[i][0]];
        for (size_t j = 1; j + 1 < m_indices[i].size(); ++j)
        {
            const Point second = m_vertices[m_indices[i][j]];
            const Point third = m_vertices[m_indices[i][j + 1]];
			const Point pointTriplet[] = { first, second, third };
			for (int i = 0; i < 3; ++i)
			{
				pushVertex(pointTriplet[i]);
				pushVertex(pointTriplet[(i + 1) % 3]);
				pushVertex(pointTriplet[(i + 2) % 3]);

			}
        }
    }

    gl->glGenVertexArrays(1, &m_vao);
    gl->glBindVertexArray(m_vao);

    gl->glGenBuffers(1, &m_vbo);
    gl->glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
    gl->glBufferData(GL_ARRAY_BUFFER, flattenedVertices.size() * sizeof(float), flattenedVertices.data(), GL_STATIC_DRAW);

    gl->glEnableVertexAttribArray(0);
    gl->glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, 3 * 4 * sizeof(float), nullptr);
    gl->glEnableVertexAttribArray(1);
    gl->glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, 3 * 4 * sizeof(float), reinterpret_cast<void*>(4 * sizeof(float)));
    gl->glEnableVertexAttribArray(2);
    gl->glVertexAttribPointer(2, 4, GL_FLOAT, GL_FALSE, 3 * 4 * sizeof(float), reinterpret_cast<void*>(2 * 4 * sizeof(float)));
    gl->glBindVertexArray(0);

    m_indexCount = static_cast<int>(flattenedVertices.size() / (3 * 4));

    m_initialized = true;
}

template <size_t Dim>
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

    QMatrix4x4 rotation;

    rotation.setToIdentity();

    float c = std::cos(context.targetPosition[0]);
    float s = std::sin(context.targetPosition[0]);

    rotation(2, 2) = c;
    rotation(2, 3) = -s;
    rotation(3, 2) = s;
    rotation(3, 3) = c;

    // 4D rotation
    m_program.setUniformValue("u_rotation", rotation);

    // Parameters
    m_program.setUniformValue("u_maxDistance", 100.0f);
    m_program.setUniformValue("u_maxSteps", 128);
    m_program.setUniformValue("u_epsilon", 0.001f);

    // Draw primitives
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);
    glDisable(GL_CULL_FACE);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);


    gl->glBindVertexArray(m_vao);
    gl->glDrawArrays(GL_TRIANGLES, 0, m_indexCount);
    gl->glBindVertexArray(0);

    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);

    m_program.release();
}

template <size_t Dim>
RenderTrigSet<Dim>::~RenderTrigSet()
{
    // OpenGL resources must be deleted with a compatible context current.
    if (QOpenGLContext::currentContext() && gl)
    {
        if (m_vbo)
            gl->glDeleteBuffers(1, &m_vbo);


        if (m_vao)
            gl->glDeleteVertexArrays(1, &m_vao);
    }
}


template class RenderTrigSet<2>;
template class RenderTrigSet<3>;
template class RenderTrigSet<4>;