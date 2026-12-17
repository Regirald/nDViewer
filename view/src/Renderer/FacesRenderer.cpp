#include "FacesRenderer.h"
#include <QOpenGLContext>
#include <QOpenGLExtraFunctions>

template <size_t Dim>
void FacesRenderer<Dim>::initializeGLResources()
{
	m_renderer.reset();

	if (!m_poly || m_poly->vertices.empty())
		return;



	std::vector<Vec<3, float>> verticesInput;
	verticesInput.reserve(m_poly->vertices.size());
	for (const auto& vertex : m_poly->vertices)
		verticesInput.push_back(vertex);   // waring conversion here!!

	PolytopeFaces faces = PolytopeFaces(verticesInput, m_poly->faces);
	auto faceIndex = faces.getFaceIndex();
	m_renderer = std::make_unique<RenderTrigSet>(verticesInput, faceIndex);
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
