#include "SimpleMaterial.hpp"
#include <cmath>
#include <algorithm>

qbRT::SimpleMaterial::SimpleMaterial()
{

}

qbRT::SimpleMaterial::~SimpleMaterial()
{

}

qbVector<double> qbRT::SimpleMaterial::ComputeColor(
	const std::vector<std::shared_ptr<qbRT::ObjectBase>> &objectList,
	const std::vector<std::shared_ptr<qbRT::LightBase>> &lightList,
	const std::shared_ptr<qbRT::ObjectBase> &currentObject,
	const qbVector<double> &intPoint,
	const qbVector<double> &localNormal,
	const qbRT::Ray &cameraRay,
	const qbVector<double> &uvCoords)
{
	// Determine the surface color: use texture if available, otherwise base color.
	qbVector<double> surfaceColor = m_baseColor;
	if (m_pTexture)
		surfaceColor = m_pTexture -> GetColor(uvCoords);

	// Compute the view direction (from intersection point toward the camera).
	qbVector<double> V = cameraRay.m_point1 - intPoint;
	V.Normalize();

	// Start with ambient contribution.
	double totalR = m_ka * surfaceColor.GetElement(0);
	double totalG = m_ka * surfaceColor.GetElement(1);
	double totalB = m_ka * surfaceColor.GetElement(2);

	// Loop over each light.
	for (auto currentLight : lightList)
	{
		double intensity;
		qbVector<double> lightColor {3};
		bool validIllum = currentLight -> ComputeIllumination(intPoint, localNormal, objectList, currentObject, lightColor, intensity);

		if (validIllum)
		{
			// Light direction.
			qbVector<double> L = (currentLight -> m_location - intPoint).Normalized();

			// --- Diffuse (Lambertian) ---
			double NdotL = std::max(0.0, qbVector<double>::dot(localNormal, L));
			double diffR = m_kd * NdotL * lightColor.GetElement(0) * surfaceColor.GetElement(0) * intensity;
			double diffG = m_kd * NdotL * lightColor.GetElement(1) * surfaceColor.GetElement(1) * intensity;
			double diffB = m_kd * NdotL * lightColor.GetElement(2) * surfaceColor.GetElement(2) * intensity;

			// --- Specular (Blinn-Phong) ---
			double specR = 0.0, specG = 0.0, specB = 0.0;
			if (m_shininess > 0.0)
			{
				// Half-vector between light and view.
				qbVector<double> H = (L + V);
				H.Normalize();
				double NdotH = std::max(0.0, qbVector<double>::dot(localNormal, H));
				double specIntensity = m_ks * pow(NdotH, m_shininess) * intensity;
				specR = specIntensity * lightColor.GetElement(0);
				specG = specIntensity * lightColor.GetElement(1);
				specB = specIntensity * lightColor.GetElement(2);
			}

			totalR += diffR + specR;
			totalG += diffG + specG;
			totalB += diffB + specB;
		}
	}

	// Clamp to [0, 1].
	totalR = std::min(totalR, 1.0);
	totalG = std::min(totalG, 1.0);
	totalB = std::min(totalB, 1.0);

	return qbVector<double> {std::vector<double>{totalR, totalG, totalB}};
}
