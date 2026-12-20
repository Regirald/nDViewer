#pragma once
#include <memory>
#include <string>

#include "Renderer/RenderImplicitFunction.h"
#include "model/ImplicitFunctionSet.h"

template <size_t Dim>
class RenderImplicitFunctionSet : public RenderImplicitFunction<Dim>
{
public:
	explicit RenderImplicitFunctionSet(std::unique_ptr<ImplicitFunctionSet<Dim>> implicitFunctionSet);

protected:
	std::string vertexShader() const override;
	std::string fragmentShader() const override;
	void setFunctionUniforms() override;
	void configureDrawState() override;
	void drawGeometry() override;

	std::unique_ptr<ImplicitFunctionSet<Dim>> m_implicitFunctionSet;
};