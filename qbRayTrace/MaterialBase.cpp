#include "MaterialBase.hpp"

qbRT::MaterialBase::MaterialBase()
{

}

qbRT::MaterialBase::~MaterialBase()
{

}

qbVector<double> qbRT::MaterialBase::ComputeColor(
	const std::vector<std::shared_ptr<qbRT::ObjectBase>> &objectList,
	const std::vector<std::shared_ptr<qbRT::LightBase>> &lightList,
	const std::shared_ptr<qbRT::ObjectBase> &currentObject,
	const qbVector<double> &intPoint,
	const qbVector<double> &localNormal,
	const qbRT::Ray &cameraRay,
	const qbVector<double> &uvCoords)
{
	// Base implementation returns the base color (no shading).
	return m_baseColor;
}
