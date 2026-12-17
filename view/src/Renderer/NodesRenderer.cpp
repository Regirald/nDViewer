#include "NodesRenderer.h"
#include "model/PolytopeNode.h"
#include <utility>
#include <vector>

template <size_t Dim>
void NodesRenderer<Dim>::initializeGLResources(bool fullShadedRendering)
{
	m_renderer.reset();
	if (!m_poly || m_poly->vertices.empty())
		return;

	//Vertices Conversion to fit dimension 3 TODO: add projection system
	std::vector<Vec<Dim, float>> vertices;
	for (const auto& vertex : m_poly->vertices)
	{
		vertices.push_back(vertex);
	}

	constexpr float m_radius = 0.25f;
	auto polytopeNode = std::make_unique<PolytopeNode<Dim>>(vertices, m_radius);
	m_renderer = std::make_unique<RenderImplicitFunctionSet<Dim>>(std::move(polytopeNode));
	m_renderer->initializeGLResources();
}

template <size_t Dim>
void NodesRenderer<Dim>::render(const ndv::RenderContext& context)
{
	if (m_renderer)
		m_renderer->render(context);
}

template class NodesRenderer<2>;
template class NodesRenderer<3>;
template class NodesRenderer<4>;
