#include <QOpenGLFunctions>
#include <utility>
#include "renderer/RenderImplicitFunctionSet.h"
#include "model/ImplicitFunctionSet.h"

template<size_t Dim>
RenderImplicitFunctionSet<Dim>::RenderImplicitFunctionSet(std::unique_ptr<ImplicitFunctionSet<Dim>> implicitFunctionSet)
	: m_implicitFunctionSet(std::move(implicitFunctionSet))
{
}

template<size_t Dim>
std::string RenderImplicitFunctionSet<Dim>::vertexShader() const
{
	return m_implicitFunctionSet->getVertexShader();
}

template<size_t Dim>
std::string RenderImplicitFunctionSet<Dim>::fragmentShader() const
{
	return m_implicitFunctionSet->getFragmentShader();
}

template<size_t Dim>
void RenderImplicitFunctionSet<Dim>::setFunctionUniforms()
{
	m_implicitFunctionSet->setGLUniforms(this->m_program);
}

template<size_t Dim>
void RenderImplicitFunctionSet<Dim>::configureDrawState()
{
	glEnable(GL_DEPTH_TEST);
	glDepthFunc(GL_LESS);
	glDepthMask(GL_TRUE);
	glDisable(GL_CULL_FACE);
}

template<size_t Dim>
void RenderImplicitFunctionSet<Dim>::drawGeometry()
{
	this->gl->glDrawArraysInstanced(
		GL_TRIANGLE_STRIP,
		0,
		4,
		m_implicitFunctionSet->m_primitiveCount * m_implicitFunctionSet->m_quadPerPrimitive);
}

template class RenderImplicitFunctionSet<2>;
template class RenderImplicitFunctionSet<3>;
template class RenderImplicitFunctionSet<4>;