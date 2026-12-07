#include <QOpenGLContext>
#include <QOpenGLFunctions>
#include <QOpenGLShaderProgram>
#include <vector>
#include "renderer/RenderImplicitFunctionSet.h"
#include "model/ImplicitFunctionSet.h"

template<size_t Dim>
RenderImplicitFunctionSet<Dim>::RenderImplicitFunctionSet(std::unique_ptr<ImplicitFunctionSet<Dim>> implicitFunctionSet)
    : m_implicitFunctionSet(std::move(implicitFunctionSet))
{
}

template<size_t Dim>
void RenderImplicitFunctionSet<Dim>::initializeGLResources()
{
    gl = QOpenGLContext::currentContext()->extraFunctions();
    gl->initializeOpenGLFunctions();


    if (!m_program.isLinked())
    {
        std::string vs = m_implicitFunctionSet->getVertexShader();
        std::string fs = m_implicitFunctionSet->getFragmentShader();


        bool flag0 = m_program.addShaderFromSourceCode(QOpenGLShader::Vertex, vs.c_str());
        bool flag1 = m_program.addShaderFromSourceCode(QOpenGLShader::Fragment, fs.c_str());
        bool flag2 = m_program.link();

        assert(flag0 && flag1 && flag2);
    }

    // -------------------------
    // Per-primitive quad
    // -------------------------
    m_implicitFunctionSet->fillVAO_VBOData(m_billboardVAOs, m_billboardVBOs);

    m_initialized = true;
}

template<size_t Dim>
void RenderImplicitFunctionSet<Dim>::render(const ndv::RenderContext& context)
{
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

    for (int i = 0; i < m_implicitFunctionSet->m_primitiveCount; ++i)
    {
        m_implicitFunctionSet->setGLUniforms(m_program, i);

        for (auto m_billboardVAO : m_billboardVAOs)
        {
            gl->glBindVertexArray(m_billboardVAO);
        }
        gl->glDrawArraysInstanced(GL_TRIANGLE_STRIP, 0, 4, m_implicitFunctionSet->m_primitiveCount * m_implicitFunctionSet->m_quadPerPrimitive);
    }
    
    gl->glBindVertexArray(0);
    m_program.release();
}


template<size_t Dim>
RenderImplicitFunctionSet<Dim>::~RenderImplicitFunctionSet()
{
    // OpenGL resources must be deleted with a compatible context current.
    if (QOpenGLContext::currentContext() && gl)
    {
		for (auto m_billboardVBO : m_billboardVBOs)
		{
			if (m_billboardVBO)
				gl->glDeleteBuffers(1, &m_billboardVBO);
		}

        for (auto m_billboardVAO : m_billboardVAOs)
        {
            if (m_billboardVAO)
                gl->glDeleteVertexArrays(1, &m_billboardVAO);
        }
    }
}

template class RenderImplicitFunctionSet<2>;
template class RenderImplicitFunctionSet<3>;
template class RenderImplicitFunctionSet<4>;