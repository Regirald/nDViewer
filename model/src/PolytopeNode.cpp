#include "PolytopeNode.h"
#include "Sphere.h"
#include "PolytopeShaderBuilder.h"

#include <QOpenGLContext>
#include <QOpenGLExtraFunctions>
#include <QOpenGLShaderProgram>
#include <QVector3D>



PolytopeNode::PolytopeNode(std::vector<Point> vertices, float radius)
	: ImplicitFunctionSet<3>(std::make_unique<Sphere>()),
	vertices(vertices),
	radius(radius)
{
	m_primitiveCount = static_cast<int>(this->vertices.size());
	initializePolytopeNodeBuffer();
}

PolytopeNode::~PolytopeNode()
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

void PolytopeNode::initializePolytopeNodeBuffer() const
{
	QOpenGLContext* context = QOpenGLContext::currentContext();
	if (!context)
		return;

	QOpenGLExtraFunctions* gl = context->extraFunctions();
	gl->initializeOpenGLFunctions();

	if (m_PolytopeNodesBuffer == 0)
	{
		std::vector<float> vertexData;
		vertexData.reserve(vertices.size() * 4);

		for (const Point& vertex : vertices)
		{
			vertexData.push_back(vertex[0]);
			vertexData.push_back(vertex[1]);
			vertexData.push_back(vertex[2]);
			vertexData.push_back(0.0f);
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


float PolytopeNode::evaluateSDF(const Point& p) const
{
	float distance = std::numeric_limits<float>::max();
	for (const Point& vertex : vertices)
	{
		const float dx = p[0] - vertex[0];
		const float dy = p[1] - vertex[1];
		const float dz = p[2] - vertex[2];
		distance = std::min(distance, std::sqrt(dx * dx + dy * dy + dz * dz) - radius);
	}
	return distance;
}


void PolytopeNode::setGLUniforms(QOpenGLShaderProgram& program, int indexCurrentPrimitive) const
{
	program.setUniformValue("u_currentSphereIndex", indexCurrentPrimitive);

	dynamic_cast<Sphere*>(m_refPrimitive.get())->setRadius(radius);

	m_refPrimitive->setGLUniforms(program);

}

const std::string PolytopeNode::getVertexShader() const
{
	return PolytopeShaderBuilder::buildVertexShader(PolytopeShaderBuilder::PolytopeShaderStyle::Node);
}

const std::string PolytopeNode::getFragmentShader() const
{
	return PolytopeShaderBuilder::buildFragmentShader();
}

const void PolytopeNode::fillVAO_VBOData(std::vector<GLuint>& m_billboardVAOs, std::vector<GLuint>& m_billboardVBOs) const
{
	QOpenGLContext* context = QOpenGLContext::currentContext();
	if (!context)
		return;

	QOpenGLExtraFunctions* gl = context->extraFunctions();
	gl->initializeOpenGLFunctions();

	m_billboardVAOs.clear();
	m_billboardVBOs.clear();

	m_billboardVAOs = {0};
	m_billboardVBOs = {0};


	for (int i = 0; i < m_billboardVAOs.size(); ++i)
	{
		const float quad[] = {
			-1.f, -1.f,
			 1.f, -1.f,
			-1.f,  1.f,
			 1.f,  1.f
		};



		gl->glGenVertexArrays(1, &m_billboardVAOs[i]);
		gl->glGenBuffers(1, &m_billboardVBOs[i]);

		gl->glBindVertexArray(m_billboardVAOs[i]);
		gl->glBindBuffer(GL_ARRAY_BUFFER, m_billboardVBOs[i]);
		gl->glBufferData(GL_ARRAY_BUFFER, sizeof(quad), quad, GL_STATIC_DRAW);

		gl->glEnableVertexAttribArray(0);
		gl->glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);

		gl->glBindVertexArray(0);
	}

	return void();
}