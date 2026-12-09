#pragma once
#include <vector>
#include "core/Vec.h"

class PolytopeFaces
{
public:
	using Point = Vec<3, float>;

	PolytopeFaces(std::vector<Vec<3, float>>& verticesInput, std::vector<std::vector<int>>& facesIndices);

	void computeFacesIndex();

	std::vector<std::vector<int>> getFaceIndex() const { return m_faceIndexOutput; }


private:
	int m_vertexPerFaceCount = 0;
	std::vector<Vec<3, float>> m_faceVerticesInput;
	std::vector<std::vector<int>> m_facesIndices;
	std::vector<std::vector<int>> m_faceIndexOutput;
};









