#pragma once
#include <QOpenGLExtraFunctions>
#include <QOpenGLShaderProgram>
#include <string>

#include "Renderer/Renderer.h"
#include "model/ImplicitFunction.h"

template <size_t Dim>
class RenderImplicitFunction : public Renderer
{
public:
	explicit RenderImplicitFunction(std::shared_ptr<ImplicitFunction<Dim>> implicitFunction);
	~RenderImplicitFunction() override;

	void initializeGLResources();
	void render(const ndv::RenderContext& context) override;

protected:
	RenderImplicitFunction() = default;

	virtual std::string vertexShader() const;
	virtual std::string fragmentShader() const;
	virtual void setFunctionUniforms();
	virtual void initializeGeometry();
	virtual void configureDrawState();
	virtual void drawGeometry();
	virtual void finishDraw();

	std::shared_ptr<ImplicitFunction<Dim>> m_implicitFunction;
	QOpenGLShaderProgram m_program;
	QOpenGLExtraFunctions* gl = nullptr;
	bool m_initialized = false;
	GLuint m_fullscreenVAO = 0;
	GLuint m_fullscreenVBO = 0;
};