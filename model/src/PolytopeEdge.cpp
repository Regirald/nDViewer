#include "PolytopeEdge.h"
#include "Cylinder.h"

#include <algorithm>
#include <cmath>
#include <limits>

template <size_t Dim>
PolytopeEdge<Dim>::PolytopeEdge(std::vector<Point>& vertices, std::vector<std::vector<int>>& edgesIndices, float radius)
	: ImplicitFunctionSet<Dim>(nullptr),
	m_vertices(vertices),
	m_edgesIndices(edgesIndices),
	m_radius(radius)

{
	this->m_primitiveCount = static_cast<int>(m_edgesIndices.size());
	this->m_quadPerPrimitive = 3;
	initializePolytopeEdgeBuffer();
}

template <size_t Dim>
PolytopeEdge<Dim>::~PolytopeEdge()
{
	if (m_polytopeEdgesIndicesBuffer == 0)
		return;

	QOpenGLContext* context = QOpenGLContext::currentContext();
	if (context)
	{
		QOpenGLExtraFunctions* gl = context->extraFunctions();
		gl->initializeOpenGLFunctions();
		gl->glDeleteBuffers(1, &m_polytopeEdgesIndicesBuffer);
	}
}
template <size_t Dim>
void PolytopeEdge<Dim>::initializePolytopeEdgeBuffer() const
{
	QOpenGLContext* context = QOpenGLContext::currentContext();
	if (!context)
		return;

	QOpenGLExtraFunctions* gl = context->extraFunctions();
	gl->initializeOpenGLFunctions();

	std::vector<int> edgesIndicesData;
	for (const auto& edgeIndices : m_edgesIndices)
	{
		edgesIndicesData.insert(edgesIndicesData.end(), edgeIndices.begin(), edgeIndices.end());
	}
	if (m_polytopeEdgesIndicesBuffer == 0)
	{

		gl->glGenBuffers(1, &m_polytopeEdgesIndicesBuffer);
		gl->glBindBuffer(GL_SHADER_STORAGE_BUFFER, m_polytopeEdgesIndicesBuffer);
		gl->glBufferData(
			GL_SHADER_STORAGE_BUFFER,
			static_cast<GLsizeiptr>(edgesIndicesData.size() * sizeof(int)),
			edgesIndicesData.data(),
			GL_STATIC_DRAW);
	}

	gl->glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 1, m_polytopeEdgesIndicesBuffer);
	gl->glBindBuffer(GL_SHADER_STORAGE_BUFFER, 0);
}

template <size_t Dim>
float PolytopeEdge<Dim>::evaluateSDF(const Point& p) const
{
	float distance = std::numeric_limits<float>::max();
	for (int i = 0; i < this->m_primitiveCount; ++i)
	{
		const Point& a = m_vertices[static_cast<size_t>(m_edgesIndices[i][0])];
		const Point& b = m_vertices[static_cast<size_t>(m_edgesIndices[i][1])];
		const float vx = b[0] - a[0];
		const float vy = b[1] - a[1];
		const float vz = b[2] - a[2];
		const float wx = p[0] - a[0];
		const float wy = p[1] - a[1];
		const float wz = p[2] - a[2];
		const float lengthSquared = vx * vx + vy * vy + vz * vz;
		const float projection = vx * wx + vy * wy + vz * wz;
		const float t = lengthSquared > 1e-8f
			? std::clamp(projection / lengthSquared, 0.0f, 1.0f)
			: 0.0f;
		const float dx = p[0] - (a[0] + t * vx);
		const float dy = p[1] - (a[1] + t * vy);
		const float dz = p[2] - (a[2] + t * vz);
		distance = std::min(distance, std::sqrt(dx * dx + dy * dy + dz * dz) - m_radius);
	}
	return distance;
}

template <size_t Dim>
void PolytopeEdge<Dim>::setGLUniforms(QOpenGLShaderProgram& program) const
{
	program.setUniformValue("u_quadPerPrimitive", this->m_quadPerPrimitive);
	program.setUniformValue("u_primitiveCount", this->m_primitiveCount);
	program.setUniformValue("u_radius", m_radius);
}

template <size_t Dim>
const std::string PolytopeEdge<Dim>::getVertexShader() const
{
	return PolytopeShaderBuilder::buildVertexShader(PolytopeShaderBuilder::PolytopeShaderStyle::Edge);
}

template <size_t Dim>
const std::string PolytopeEdge<Dim>::getFragmentShader() const
{
	return PolytopeShaderBuilder::buildFragmentShader(PolytopeShaderBuilder::PolytopeShaderStyle::Edge);
}


template class PolytopeEdge<2>;
template class PolytopeEdge<3>;
template class PolytopeEdge<4>;
