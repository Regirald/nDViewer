#include "PolytopeFace.h"
#include "Face.h"

#include <algorithm>
#include <cmath>
#include <limits>

PolytopeFace::PolytopeFace(std::vector<std::vector<Point>> faceVertices)
	: ImplicitFunctionSet<3>(std::make_unique<Face>(faceVertices.empty() ? std::vector<Vec<3, float>>{} : faceVertices.front())),
	m_faceVertices(faceVertices)
{
	m_primitiveCount = static_cast<int>(m_faceVertices.size());
	m_vertexPerFaceCount = m_faceVertices.empty() ? 0 : static_cast<int>(m_faceVertices.front().size());
	m_quadPerPrimitive = std::max(1, m_vertexPerFaceCount - 2);
	initializePolytopeFaceBuffer();
}

PolytopeFace::~PolytopeFace()
{
	if (m_polytopeFaceBuffer == 0)
		return;

	QOpenGLContext* context = QOpenGLContext::currentContext();
	if (context)
	{
		QOpenGLExtraFunctions* gl = context->extraFunctions();
		gl->initializeOpenGLFunctions();
		gl->glDeleteBuffers(1, &m_polytopeFaceBuffer);
	}
}

float PolytopeFace::evaluateSDF(const Point& p) const
{
	return 0.0f;
}


void PolytopeFace::initializePolytopeFaceBuffer() const
{
	QOpenGLContext* context = QOpenGLContext::currentContext();
	if (!context)
		return;

	QOpenGLExtraFunctions* gl = context->extraFunctions();
	gl->initializeOpenGLFunctions();

	if (m_polytopeFaceBuffer == 0)
	{
		std::vector<std::vector<std::vector<float>>> faceData;
		faceData.reserve(m_primitiveCount * m_vertexPerFaceCount * 4);

		for (int i = 0; i < m_primitiveCount; ++i)
		{
			for (int j = 0; j < m_vertexPerFaceCount; ++j)
			{
				const Point& faceVertices = m_faceVertices[static_cast<size_t>(i)][static_cast<size_t>(j)];
				faceData.push_back({ { faceVertices[0], faceVertices[1], faceVertices[2], 0.0f } });
			}
		}

		gl->glGenBuffers(1, &m_polytopeFaceBuffer);
		gl->glBindBuffer(GL_SHADER_STORAGE_BUFFER, m_polytopeFaceBuffer);
		gl->glBufferData(
			GL_SHADER_STORAGE_BUFFER,
			static_cast<GLsizeiptr>(faceData.size() * sizeof(float)),
			faceData.data(),
			GL_STATIC_DRAW);
	}

	gl->glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 1, m_polytopeFaceBuffer);
	gl->glBindBuffer(GL_SHADER_STORAGE_BUFFER, 0);
}


void PolytopeFace::setGLUniforms(QOpenGLShaderProgram& program) const
{
	program.setUniformValue("u_quadPerPrimitive", m_quadPerPrimitive);
	program.setUniformValue("u_vertexPerPrimitive", m_vertexPerFaceCount);

	m_refPrimitive->setGLUniforms(program);
}


const std::string PolytopeFace::getVertexShader() const
{
	return PolytopeShaderBuilder::buildVertexShader(PolytopeShaderBuilder::PolytopeShaderStyle::Face);
}

const std::string PolytopeFace::getFragmentShader() const
{
	return PolytopeShaderBuilder::buildFragmentShader();
}