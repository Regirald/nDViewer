#include "PolytopeNode.h"
#include "Sphere.h"
#include "PolytopeShaderBuilder.h"

#include <QOpenGLContext>
#include <QOpenGLExtraFunctions>
#include <QOpenGLShaderProgram>
#include <QVector3D>


template <size_t Dim>
PolytopeNode<Dim>::PolytopeNode(std::vector<Point>& vertices, float radius)
	: ImplicitFunctionSet<Dim>(nullptr),
	m_vertices(vertices),
	m_radius(radius)
{
	this->m_primitiveCount = static_cast<int>(m_vertices.size());
	this->m_quadPerPrimitive = 1;
	initializePolytopeNodeBuffer();
}

template <size_t Dim>
PolytopeNode<Dim>::~PolytopeNode()
{
	if (m_PolytopeNodesBuffer == 0)
		return;

	QOpenGLContext* context = QOpenGLContext::currentContext();
	if (context)
	{
		QOpenGLExtraFunctions* gl = context->extraFunctions();
		gl->initializeOpenGLFunctions();
		gl->glDeleteBuffers(1, &m_PolytopeNodesBuffer);
	}
}

template <size_t Dim>
void PolytopeNode<Dim>::initializePolytopeNodeBuffer() const
{
	QOpenGLContext* context = QOpenGLContext::currentContext();
	if (!context)
		return;

	QOpenGLExtraFunctions* gl = context->extraFunctions();
	gl->initializeOpenGLFunctions();

	if (m_PolytopeNodesBuffer == 0)
	{
		std::vector<float> vertexData;
		vertexData.reserve(m_vertices.size() * 4);

		for (const Point& vertex : m_vertices)
		{
			vertexData.push_back(vertex[0]);
			vertexData.push_back(vertex[1]);
			vertexData.push_back(vertex[2]);
			vertexData.push_back(vertex[3]);
		}

		gl->glGenBuffers(1, &m_PolytopeNodesBuffer);
		gl->glBindBuffer(GL_SHADER_STORAGE_BUFFER, m_PolytopeNodesBuffer);
		gl->glBufferData(
			GL_SHADER_STORAGE_BUFFER,
			static_cast<GLsizeiptr>(vertexData.size() * sizeof(float)),
			vertexData.data(),
			GL_STATIC_DRAW);
	}

	gl->glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 0, m_PolytopeNodesBuffer);
	gl->glBindBuffer(GL_SHADER_STORAGE_BUFFER, 0);
}

template <size_t Dim>
float PolytopeNode<Dim>::evaluateSDF(const Point& p) const
{
	float distance = std::numeric_limits<float>::max();
	for (const Point& vertex : m_vertices)
	{
		const float dx = p[0] - vertex[0];
		const float dy = p[1] - vertex[1];
		const float dz = p[2] - vertex[2];
		distance = std::min(distance, std::sqrt(dx * dx + dy * dy + dz * dz) - m_radius);
	}
	return distance;
}

template <size_t Dim>
void PolytopeNode<Dim>::setGLUniforms(QOpenGLShaderProgram& program) const
{
	program.setUniformValue("u_quadPerPrimitive", this->m_quadPerPrimitive);
	program.setUniformValue("u_primitiveCount", this->m_primitiveCount);
	program.setUniformValue("u_radius", m_radius);

}

template <size_t Dim>
const std::string PolytopeNode<Dim>::getVertexShader() const
{
	return PolytopeShaderBuilder::buildVertexShader(PolytopeShaderBuilder::PolytopeShaderStyle::Node);
}

template <size_t Dim>
const std::string PolytopeNode<Dim>::getFragmentShader() const
{
	return PolytopeShaderBuilder::buildFragmentShader(PolytopeShaderBuilder::PolytopeShaderStyle::Node);
}

template class PolytopeNode<2>;
template class PolytopeNode<3>;
template class PolytopeNode<4>;	
