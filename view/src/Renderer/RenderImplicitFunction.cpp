#include <QOpenGLContext>
#include <QOpenGLFunctions>
#include <QOpenGLShaderProgram>
#include <utility>
#include "renderer/RenderImplicitFunction.h"
#include "model/ImplicitFunction.h"

template<size_t Dim>
RenderImplicitFunction<Dim>::RenderImplicitFunction(std::shared_ptr<ImplicitFunction<Dim>> implicitFunction)
	: m_implicitFunction(std::move(implicitFunction))
{
}

template<size_t Dim>
std::string RenderImplicitFunction<Dim>::vertexShader() const
{
	return m_implicitFunction->getVertexShader();
}

template<size_t Dim>
std::string RenderImplicitFunction<Dim>::fragmentShader() const
{
	return m_implicitFunction->getFragmentShader();
}

template<size_t Dim>
void RenderImplicitFunction<Dim>::setFunctionUniforms()
{
	if (m_implicitFunction)
		m_implicitFunction->setGLUniforms(m_program);
}

template<size_t Dim>
void RenderImplicitFunction<Dim>::initializeGeometry()
{
	const float quad[] = {
		-1.f, -1.f,
		 1.f, -1.f,
		-1.f,  1.f,
		 1.f,  1.f
	};

	gl->glGenVertexArrays(1, &m_fullscreenVAO);
	gl->glGenBuffers(1, &m_fullscreenVBO);
	gl->glBindVertexArray(m_fullscreenVAO);
	gl->glBindBuffer(GL_ARRAY_BUFFER, m_fullscreenVBO);
	gl->glBufferData(GL_ARRAY_BUFFER, sizeof(quad), quad, GL_STATIC_DRAW);
	gl->glEnableVertexAttribArray(0);
	gl->glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), nullptr);
	gl->glBindVertexArray(0);
}

template<size_t Dim>
void RenderImplicitFunction<Dim>::configureDrawState()
{
	gl->glEnable(GL_DEPTH_TEST);
	gl->glEnable(GL_BLEND);
	gl->glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}

template<size_t Dim>
void RenderImplicitFunction<Dim>::drawGeometry()
{
	gl->glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
}

template<size_t Dim>
void RenderImplicitFunction<Dim>::finishDraw()
{
}

template<size_t Dim>
void RenderImplicitFunction<Dim>::initializeGLResources()
{
	gl = QOpenGLContext::currentContext()->extraFunctions();
	gl->initializeOpenGLFunctions();

	if (!m_program.isLinked())
	{
		const std::string vs = vertexShader();
		const std::string fs = fragmentShader();

		const bool vertexShaderAdded = m_program.addShaderFromSourceCode(QOpenGLShader::Vertex, vs.c_str());
		const bool fragmentShaderAdded = m_program.addShaderFromSourceCode(QOpenGLShader::Fragment, fs.c_str());
		const bool linked = m_program.link();
		assert(vertexShaderAdded && fragmentShaderAdded && linked);
	}

	if (!m_fullscreenVAO)
		initializeGeometry();

	m_initialized = true;
}

template<size_t Dim>
void RenderImplicitFunction<Dim>::render(const ndv::RenderContext& context)
{
	if (!m_initialized)
		initializeGLResources();

	assert(m_program.bind());

	setFunctionUniforms();

	m_program.setUniformValue("u_cameraPos", context.cameraPosition);
	m_program.setUniformValue("u_lightDir", context.lightningDirection);
	m_program.setUniformValue("u_view", context.view);
	m_program.setUniformValue("u_invView", context.view.inverted());
	m_program.setUniformValue("u_projection", context.projection);
	m_program.setUniformValue("u_invProjection", context.projection.inverted());
	m_program.setUniformValue("u_viewProjection", context.projection * context.view);
	m_program.setUniformValue("u_rotation", context.rotation);

	m_program.setUniformValue("u_maxDistance", 100.0f);
	m_program.setUniformValue("u_maxSteps", 128);
	m_program.setUniformValue("u_epsilon", 0.001f);

	configureDrawState();
	gl->glBindVertexArray(m_fullscreenVAO);
	drawGeometry();
	gl->glBindVertexArray(0);
	finishDraw();

	m_program.release();
}

template<size_t Dim>
RenderImplicitFunction<Dim>::~RenderImplicitFunction()
{
	if (QOpenGLContext::currentContext() && gl)
	{
		if (m_fullscreenVBO)
			gl->glDeleteBuffers(1, &m_fullscreenVBO);

		if (m_fullscreenVAO)
			gl->glDeleteVertexArrays(1, &m_fullscreenVAO);
	}
}

template class RenderImplicitFunction<2>;
template class RenderImplicitFunction<3>;
template class RenderImplicitFunction<4>;