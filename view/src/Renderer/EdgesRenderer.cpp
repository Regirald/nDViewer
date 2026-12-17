#include "EdgesRenderer.h"
#include <QOpenGLContext>
#include <QOpenGLExtraFunctions>

template <size_t Dim>
void EdgesRenderer<Dim>::initializeGLResources(bool fullShadedRendering)
{
	m_renderer.reset();

	if (!m_poly || m_poly->vertices.empty())
		return;

	std::vector<Vec<Dim, float>> vertices;
	std::vector<std::vector<int>> edgesIndices;

	for (const auto& e : m_poly->edges)
	for (const auto& e : m_poly->edges)
		edgesIndices.push_back(e);
	for (const auto& vertex : m_poly->vertices)
		vertices.push_back(vertex);

	constexpr float radius = 0.1f;
	auto edgeSet = std::make_unique<PolytopeEdge<Dim>>(vertices, edgesIndices, radius);
	m_renderer = std::make_unique<RenderImplicitFunctionSet<Dim>>(std::move(edgeSet));
	m_renderer->initializeGLResources();
}

template <size_t Dim>
void EdgesRenderer<Dim>::render(const ndv::RenderContext& context)
{
	if (m_renderer)
		m_renderer->render(context);
}

template class EdgesRenderer<2>;
template class EdgesRenderer<3>;
template class EdgesRenderer<4>;
