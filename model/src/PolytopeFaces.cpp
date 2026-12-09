#include "PolytopeFaces.h"

#include <algorithm>
#include <cmath>
#include <limits>

PolytopeFaces::PolytopeFaces(std::vector<Vec<3, float>>& verticesInput, std::vector<std::vector<int>>& facesIndices)
	: m_faceVerticesInput(verticesInput), m_facesIndices(facesIndices)
{
	m_vertexPerFaceCount = m_facesIndices.empty() ? 0 : static_cast<int>(m_facesIndices.front().size());
	computeFacesIndex();

}


void PolytopeFaces::computeFacesIndex()
{
	if (m_vertexPerFaceCount < 3)
		return;

	std::vector<int> verticesIndex(m_faceVerticesInput.size());
	for (int i = 0; i < m_faceVerticesInput.size(); ++i)
	{
		verticesIndex[i] = i;
	}

	m_faceIndexOutput.resize(m_facesIndices.size());


	for (int i = 0; i < m_facesIndices.size(); ++i)
	{
		m_faceIndexOutput[i].resize(m_vertexPerFaceCount, 0);
		Point centroid(0.0f);

		for (int j = 0; j < m_vertexPerFaceCount; ++j)
		{
			centroid += m_faceVerticesInput[m_facesIndices[i][j]];
		}
		centroid /= static_cast<float>(m_vertexPerFaceCount);

		// Build local 2D frame (u,v) in the face plane.
		auto a = m_faceVerticesInput[m_facesIndices[i][1]] - m_faceVerticesInput[m_facesIndices[i][0]];
		auto b = m_faceVerticesInput[m_facesIndices[i][2]] - m_faceVerticesInput[m_facesIndices[i][0]];
		Point n = cross3D(a, b);
		Point u = m_faceVerticesInput[m_facesIndices[i][0]] - centroid;
		Point v = cross3D(n, u);
		n = normalize(n);
		u = normalize(u);
		v = normalize(v);


		// Angle sort around centroid
		std::vector<std::pair<float, int>> angs;
		angs.reserve(m_vertexPerFaceCount);
		for (size_t j = 0; j < m_vertexPerFaceCount; ++j)
		{
			Point r = m_faceVerticesInput[m_facesIndices[i][j]] - centroid;
			float x = dot(u, r);
			float y = dot(v, r);
			float a = std::atan2(y, x);
			angs.emplace_back(a, verticesIndex[m_facesIndices[i][j]]);
		}

		std::sort(angs.begin(), angs.end(),
			[](const std::pair<float, int>& A, const std::pair<float, int>& B)
			{
				return A.first < B.first;
			});

		for (size_t j = 0; j < m_vertexPerFaceCount; ++j)
		{
			m_faceIndexOutput[i][j] = angs[j].second;
		}
	}

}