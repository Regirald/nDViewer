#include <vector>
#include "renderer/RenderTrigSet.h"
#include "model/PolytopeShaderBuilder.h"

template <size_t Dim>
std::string RenderTrigSet<Dim>::vertexShader() const
{
    return PolytopeShaderBuilder::buildVertexShader(PolytopeShaderBuilder::PolytopeShaderStyle::Face);
}

template <size_t Dim>
std::string RenderTrigSet<Dim>::fragmentShader() const
{
    return PolytopeShaderBuilder::buildFragmentShader(PolytopeShaderBuilder::PolytopeShaderStyle::Face);
}

template <size_t Dim>
void RenderTrigSet<Dim>::setFunctionUniforms()
{
}

template <size_t Dim>
void RenderTrigSet<Dim>::initializeGeometry()
{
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
            for (int vertexIndex = 0; vertexIndex < 3; ++vertexIndex)
            {
                pushVertex(pointTriplet[vertexIndex]);
                pushVertex(pointTriplet[(vertexIndex + 1) % 3]);
                pushVertex(pointTriplet[(vertexIndex + 2) % 3]);
            }
        }
    }

    this->gl->glGenVertexArrays(1, &this->m_fullscreenVAO);
    this->gl->glBindVertexArray(this->m_fullscreenVAO);
    this->gl->glGenBuffers(1, &this->m_fullscreenVBO);
    this->gl->glBindBuffer(GL_ARRAY_BUFFER, this->m_fullscreenVBO);
    this->gl->glBufferData(GL_ARRAY_BUFFER, flattenedVertices.size() * sizeof(float), flattenedVertices.data(), GL_STATIC_DRAW);

    this->gl->glEnableVertexAttribArray(0);
    this->gl->glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, 3 * 4 * sizeof(float), nullptr);
    this->gl->glEnableVertexAttribArray(1);
    this->gl->glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, 3 * 4 * sizeof(float), reinterpret_cast<void*>(4 * sizeof(float)));
    this->gl->glEnableVertexAttribArray(2);
    this->gl->glVertexAttribPointer(2, 4, GL_FLOAT, GL_FALSE, 3 * 4 * sizeof(float), reinterpret_cast<void*>(2 * 4 * sizeof(float)));
    this->gl->glBindVertexArray(0);

    m_indexCount = static_cast<int>(flattenedVertices.size() / (3 * 4));
}

template <size_t Dim>
void RenderTrigSet<Dim>::configureDrawState()
{
    this->gl->glEnable(GL_DEPTH_TEST);
    this->gl->glDepthFunc(GL_LESS);
    this->gl->glDisable(GL_CULL_FACE);
    this->gl->glEnable(GL_BLEND);
    this->gl->glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    this->gl->glDepthMask(GL_FALSE);
}

template <size_t Dim>
void RenderTrigSet<Dim>::drawGeometry()
{
    this->gl->glDrawArrays(GL_TRIANGLES, 0, m_indexCount);
}

template <size_t Dim>
void RenderTrigSet<Dim>::finishDraw()
{
    this->gl->glDepthMask(GL_TRUE);
    this->gl->glDisable(GL_BLEND);
}

template class RenderTrigSet<2>;
template class RenderTrigSet<3>;
template class RenderTrigSet<4>;
