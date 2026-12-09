#pragma once
#include <QOpenGLExtraFunctions>
#include <QOpenGLShaderProgram>

#include "core/Vec.h"
#include "Renderer/Renderer.h"

template <size_t Dim>
class RenderTrigSet : public Renderer
{
public:
	explicit RenderTrigSet(std::vector<std::vector<Vec<Dim, float>>>& vertices, std::vector<std::vector<int>>& indices)
		:	m_vertices(vertices), m_indices(indices) {};

	~RenderTrigSet();

	void initializeGLResources();
	void render(const ndv::RenderContext& context) override;

	std::vector<std::vector<Vec<Dim, float>>> m_vertices;
	std::vector<std::vector<int>> m_indices;

	QOpenGLShaderProgram m_program;
	QOpenGLExtraFunctions* gl = nullptr;

	bool m_initialized = false;
	bool m_isTransparent = false;
	int m_indexCount = 0;

	GLuint m_vbo = 0;
	GLuint m_ebo = 0;

};