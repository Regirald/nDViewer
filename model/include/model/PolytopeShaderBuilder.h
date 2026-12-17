#pragma once

#include "ShaderBuilder.h"

#include <algorithm>
#include <string>


class PolytopeShaderBuilder : public ShaderBuilder
{
public:
	enum class PolytopeShaderStyle
	{
		Node,
		Edge,
		Face
	};

	static std::string buildVertexShader(PolytopeShaderStyle style)
	{
		std::string shader;
		switch (style)	
		{
		case PolytopeShaderBuilder::PolytopeShaderStyle::Node:
			shader =
#include "PolytopeNodeVertexShader.glsl"
				;
			break;
		case PolytopeShaderBuilder::PolytopeShaderStyle::Edge:
			shader =
#include "PolytopeEdgeVertexShader.glsl"
				;
			break;
		case PolytopeShaderBuilder::PolytopeShaderStyle::Face:
			shader =
#include "PolytopeFaceVertexShader.glsl"
				;
			break;
		default:
			break;
		}

		return shader;
	}

	static std::string buildFragmentShader(PolytopeShaderStyle style)
	{
		if (style == PolytopeShaderStyle::Face)
		{
			std::string shader =
#include "PolytopeFaceFragmentShader.glsl"
				;
			return shader;
		}
		if (style == PolytopeShaderStyle::Node || style == PolytopeShaderStyle::Edge)
		{
			std::string shader =
#include "PolytopeFragmentShader.glsl"
			;

			std::string intersectionMethod;
			std::string shaderFunction;
			
			if (style == PolytopeShaderStyle::Node)
			{
				intersectionMethod =
					"vec3 center = getSphereCenter();\n"
					"if (!intersectSphere(rayOrigin, rayDir, center, u_radius, t))\n"
					"{\n"
					"	discard;\n"
					" }\n";

				shaderFunction = 
					"shadeSphere(hitPosition, center, rayDir);";
			}
			else if (style == PolytopeShaderStyle::Edge)
			{
				intersectionMethod =
					"		 vec3 normal;\n"	
					"        vec3 a;\n"
					"        vec3 b;\n"
					"        getEdgeEndpoints(a, b);\n"
					"        if (!intersectCapsule(rayOrigin, rayDir, a, b, u_radius, t, normal))\n"
					"        {\n"
					"            discard;\n"
					"		 }";

				shaderFunction = 
					"shadeEdge(normal, rayDir);";
			}

			replaceMarker(shader, "/*__POLYTOPE_INTERSECTION_METHOD__*/", intersectionMethod);
			replaceMarker(shader, "/*__POLYTOPE_SHADE_FUNCTION__*/", shaderFunction);
			return shader;
		}
		return std::string();
	}

};
