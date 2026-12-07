#pragma once

#include "ImplicitFunctionSet.h"
#include "PolytopeShaderBuilder.h"

#include <QOpenGLContext>
#include <QOpenGLExtraFunctions>
#include <QOpenGLShaderProgram>

#include <string>
#include <vector>

class PolytopeFace : public ImplicitFunctionSet<3>
{
public:

public:
	using Point = typename ImplicitFunctionSet<3>::Point;

	PolytopeFace(std::vector<std::vector<Point>> faceVertices);
	~PolytopeFace() override;

	float evaluateSDF(const Point& p) const override;
	void setGLUniforms(QOpenGLShaderProgram& program) const override;
	const std::string getFragmentShader() const override;
	const std::string getVertexShader() const override;

	void initializePolytopeFaceBuffer() const;

	int m_vertexPerFaceCount = 0;
	std::vector<std::vector<Point>> m_faceVertices;
	mutable GLuint m_polytopeFaceBuffer = 0;
};









