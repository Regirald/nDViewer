#include "PolytopeFaces.h"
#include "Face.h"

#include <algorithm>
#include <cmath>
#include <limits>

PolytopeFaces::PolytopeFaces(std::vector<std::vector<Point>>& faceVertices)
	: m_faceVerticesInput(faceVertices)
{
	m_vertexPerFaceCount = m_faceVerticesInput.empty() ? 0 : static_cast<int>(m_faceVerticesInput.front().size());
	computeFacesIndex();

}


void PolytopeFaces::computeFacesIndex()
{
	if (m_vertexPerFaceCount <= 3)
		return;

	m_faceIndexOutput.resize(m_faceVerticesInput.size());

	for (int i = 0; i < m_faceVerticesInput.size(); ++i)
	{
		m_faceIndexOutput[i].resize(m_vertexPerFaceCount, 0);
		Point centroid(0.0f);

		for (const auto& vertex : m_faceVerticesInput[i])
		{
			centroid += vertex;
		}
		centroid /= static_cast<float>(m_vertexPerFaceCount);

		// Build local 2D frame (u,v) in the face plane.
		Point n = cross3D(m_faceVerticesInput[i][1] - m_faceVerticesInput[i][0], m_faceVerticesInput[i][2] - m_faceVerticesInput[i][0]);
		Point u = m_faceVerticesInput[i][0] - centroid;
		Point v = cross3D(n, u);
		n = normalize(n);
		u = normalize(u);
		v = normalize(v);


		// Angle sort around centroid
		std::vector<std::pair<float, int>> angs;
		angs.reserve(m_vertexPerFaceCount);
		for (size_t j = 0; j < m_vertexPerFaceCount; ++j)
		{
			Point r = m_faceVerticesInput[i][j] - centroid;
			float x = dot(u, r);
			float y = dot(v, r);
			float a = std::atan2(y, x);
			angs.emplace_back(a, j);
		}

		std::sort(angs.begin(), angs.end(),
			[](const std::pair<float, int>& A, const std::pair<float, int>& B)
			{
				return A.first < B.first;
			});

		for (size_t j = 0; j < m_vertexPerFaceCount; ++j)
		{
			m_faceIndexOutput[i][j] = static_cast<int>(angs[j].second);
		}
	}

}