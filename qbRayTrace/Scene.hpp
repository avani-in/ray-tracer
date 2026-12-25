#ifndef SCENE_H
#define SCENE_H

#include <memory>
#include <vector>
#include <SDL2/SDL.h>
#include "qbImage.hpp"
#include "Camera.hpp"
#include "objsphere.hpp"
#include "objplane.hpp"
#include "objcylinder.hpp"
#include "pointlight.hpp"
#include "GTransform.hpp"
#include "MaterialBase.hpp"
#include "SimpleMaterial.hpp"
#include "CheckerTexture.hpp"

namespace qbRT
{
class Scene
{
public:
	//default constructor
	Scene();

	// function to perform the rendering
	bool Render(qbImage &outputImage);

	//private functions
	private:
		// Find closest intersection.
		bool CastRay(const qbRT::Ray &castRay, std::shared_ptr<qbRT::ObjectBase> &closestObject,
			qbVector<double> &closestIntPoint, qbVector<double> &closestNormal, qbVector<double> &closestColor,
			qbVector<double> &closestUV);

		// Recursively compute color for a ray (handles reflection + refraction).
		qbVector<double> RenderRay(const qbRT::Ray &castRay, int remainingBounces);

	//private members
	private:
		int m_maxReflectionDepth = 3;
		//camera that we will use
		qbRT::Camera m_camera;

		//list of objects in scene
		std::vector<std::shared_ptr<qbRT::ObjectBase>> m_objectList;

		//list of lights in scene
		std::vector<std::shared_ptr<qbRT::LightBase>> m_lightList;
};

}
#endif
