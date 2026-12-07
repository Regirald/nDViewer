#include "FacesRenderer.h"
#include <QOpenGLContext>
#include <QOpenGLExtraFunctions>

template <size_t Dim>
void FacesRenderer<Dim>::initializeGLResources()
{
	m_renderer.reset();

	if (!m_poly || m_poly->vertices.empty())
		return;

	std::vector<std::vector<Vec<3, float>>> facesVertices;

	for (const auto& face : m_poly->faces)
	{
		std::vector<Vec<3, float>> vertices;

		vertices.reserve(face.size());
		for (int idx : face)
			vertices.push_back(m_poly->vertices[idx]);

		facesVertices.push_back(std::move(vertices));
	}
	auto plane = std::make_unique<PolytopeFace>(facesVertices);
	m_renderer = std::make_unique<RenderImplicitFunctionSet<3>>(std::move(plane));
	m_renderer->m_isTransparent = true;  // Mark face renderers as transparent
	m_renderer->initializeGLResources();
}

template <size_t Dim>
void FacesRenderer<Dim>::render(const ndv::RenderContext& context)
{
	if (m_renderer)
		m_renderer->render(context);
}

template class FacesRenderer<2>;
template class FacesRenderer<3>;
template class FacesRenderer<4>;
