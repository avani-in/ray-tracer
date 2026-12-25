#include "CheckerTexture.hpp"
#include <cmath>

qbRT::Texture::CheckerTexture::CheckerTexture()
{

}

qbRT::Texture::CheckerTexture::~CheckerTexture()
{

}

qbVector<double> qbRT::Texture::CheckerTexture::GetColor(const qbVector<double> &uvCoords)
{
	// Apply UV transform.
	double u = uvCoords.GetElement(0) * m_uvScale.GetElement(0) + m_uvOffset.GetElement(0);
	double v = uvCoords.GetElement(1) * m_uvScale.GetElement(1) + m_uvOffset.GetElement(1);

	// Checker pattern: alternate based on floor of scaled coordinates.
	int check = static_cast<int>(floor(u)) + static_cast<int>(floor(v));

	if (check % 2 == 0)
		return m_color1;
	else
		return m_color2;
}
