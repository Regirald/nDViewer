#pragma once

#include "ImplicitFunctionSet.h"
#include "PolytopeShaderBuilder.h"

#include <QOpenGLContext>
#include <QOpenGLExtraFunctions>
#include <QOpenGLShaderProgram>

#include <string>
#include <vector>

template <size_t Dim>
class PolytopeEdge : public ImplicitFunctionSet<Dim>
{
public:
	using Point = typename ImplicitFunctionSet<Dim>::Point;

	PolytopeEdge(std::vector<Point>& vertices, std::vector<std::vector<int>>& edgesIndices, float radius);
	~PolytopeEdge() override;

	float evaluateSDF(const Point& p) const override;
	void setGLUniforms(QOpenGLShaderProgram& program) const override;
	const std::string getFragmentShader() const override;
	const std::string getVertexShader() const override;

	void initializePolytopeEdgeBuffer() const;

	std::vector<Point> m_vertices;
	std::vector<std::vector<int>> m_edgesIndices;
	float m_radius;
	mutable GLuint m_polytopeEdgesIndicesBuffer = 0;
};
