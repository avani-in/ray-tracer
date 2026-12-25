#ifndef SIMPLEMATERIAL_H
#define SIMPLEMATERIAL_H

#include "MaterialBase.hpp"

namespace qbRT
{
class SimpleMaterial : public MaterialBase
{
public:
	SimpleMaterial();
	virtual ~SimpleMaterial() override;

	virtual qbVector<double> ComputeColor(
		const std::vector<std::shared_ptr<qbRT::ObjectBase>> &objectList,
		const std::vector<std::shared_ptr<qbRT::LightBase>> &lightList,
		const std::shared_ptr<qbRT::ObjectBase> &currentObject,
		const qbVector<double> &intPoint,
		const qbVector<double> &localNormal,
		const qbRT::Ray &cameraRay,
		const qbVector<double> &uvCoords) override;

public:
	// Phong coefficients.
	double m_ka = 0.1;  // ambient
	double m_kd = 0.6;  // diffuse
	double m_ks = 0.3;  // specular
};
}

#endif
