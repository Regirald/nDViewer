#pragma once
#include "Renderer/Renderer.h"
#include "model/PolytopeFace.h"
#include "Renderer/RenderImplicitFunctionSet.h"
#include "model/GeometryFromTopology.h"
#include <memory>
#include <vector>

template <size_t Dim>
class FacesRenderer : public Renderer
{
public:
	FacesRenderer(PolytopeGeometry<Dim>* poly) : m_poly(poly) {}
	void initializeGLResources();
	void render(const ndv::RenderContext& context) override;

private:
	PolytopeGeometry<Dim>* m_poly = nullptr;
	std::unique_ptr<RenderImplicitFunctionSet<3>> m_renderer;
};
