#ifndef MATERIALBASE_H
#define MATERIALBASE_H

#include <memory>
#include <vector>
#include "./qbLinAlg/qbVector.h"
#include "Ray.hpp"
#include "objectbase.hpp"
#include "lightbase.hpp"
#include "TextureBase.hpp"

namespace qbRT
{
class MaterialBase
{
public:
	MaterialBase();
	virtual ~MaterialBase();

	// Compute the color at the given point.
	virtual qbVector<double> ComputeColor(
		const std::vector<std::shared_ptr<qbRT::ObjectBase>> &objectList,
		const std::vector<std::shared_ptr<qbRT::LightBase>> &lightList,
		const std::shared_ptr<qbRT::ObjectBase> &currentObject,
		const qbVector<double> &intPoint,
		const qbVector<double> &localNormal,
		const qbRT::Ray &cameraRay,
		const qbVector<double> &uvCoords);

public:
	// Base color.
	qbVector<double> m_baseColor {std::vector<double>{1.0, 1.0, 1.0}};

	// Reflectivity.
	double m_reflectivity = 0.0;

	// Shininess (specular exponent).
	double m_shininess = 0.0;

	// Transparency (0 = opaque, 1 = fully transparent).
	double m_transparency = 0.0;

	// Index of refraction (1.0 = air, 1.5 = glass, 1.33 = water).
	double m_ior = 1.0;

	// Optional texture (overrides m_baseColor if set).
	std::shared_ptr<qbRT::Texture::TextureBase> m_pTexture;
};
}

#endif
