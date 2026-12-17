#pragma once

#include "ImplicitFunctionSet.h"

#include <string>
#include <vector>

template <size_t Dim>
class PolytopeNode : public ImplicitFunctionSet<Dim>
{
public:
	using Point = typename ImplicitFunctionSet<Dim>::Point;



	PolytopeNode(std::vector<Point>& vertices, float radius);
	~PolytopeNode() override;


	float evaluateSDF(const Point& p) const override;

	void setGLUniforms(QOpenGLShaderProgram& program) const override;
	const std::string getFragmentShader() const override;
	const std::string getVertexShader() const override;

	void initializePolytopeNodeBuffer() const;

	std::vector<Point> m_vertices;
	float m_radius;
	mutable GLuint m_PolytopeNodesBuffer = 0;

};

