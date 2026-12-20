#pragma once
#include <string>
#include <vector>

#include "core/Vec.h"
#include "Renderer/RenderImplicitFunction.h"

template <size_t Dim>
class RenderTrigSet : public RenderImplicitFunction<Dim>
{
	using Point = Vec<Dim, float>;
public:
	explicit RenderTrigSet(std::vector<Point>& vertices, std::vector<std::vector<int>>& indices)
		: m_vertices(vertices), m_indices(indices) {}

protected:
	std::string vertexShader() const override;
	std::string fragmentShader() const override;
	void setFunctionUniforms() override;
	void initializeGeometry() override;
	void configureDrawState() override;
	void drawGeometry() override;
	void finishDraw() override;

	std::vector<Point> m_vertices;
	std::vector<std::vector<int>> m_indices;
	int m_indexCount = 0;
};