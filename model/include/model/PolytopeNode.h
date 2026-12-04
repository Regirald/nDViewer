#pragma once

#include "ImplicitFunctionSet.h"

#include <string>
#include <vector>

class PolytopeNode : public ImplicitFunctionSet<3>
{
public:
	using Point = typename ImplicitFunctionSet<3>::Point;



	PolytopeNode(std::vector<Point> vertices, float radius);
	~PolytopeNode() override;


	float evaluateSDF(const Point& p) const override;

	void setGLUniforms(QOpenGLShaderProgram& program, int indexCurrentPrimitive) const override;
	const std::string getFragmentShader() const override;
	const std::string getVertexShader() const override;
	const void fillVAO_VBOData(std::vector<GLuint>& m_billboardVAOs, std::vector<GLuint>& m_billboardVBOs) const override;


	void initializePolytopeNodeBuffer() const;

	std::vector<Point> vertices;
	float radius;
	mutable GLuint m_PolytopeNodesBuffer = 0;

};

