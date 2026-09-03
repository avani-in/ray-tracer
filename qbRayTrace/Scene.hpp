#ifndef SCENE_H
#define SCENE_H

#include <memory>
#include <vector>
#include <SDL2/SDL.h>
#include "qbImage.hpp"
#include "Camera.hpp"
#include "objsphere.hpp"
#include "pointlight.hpp"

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

	//private members
	private:
		//camera that we will use
		qbRT::Camera m_camera;

		//list of objects in scene
		std::vector<std::shared_ptr<qbRT::ObjectBase>> m_objectList;

		//list of lights in scene
		std::vector<std::shared_ptr<qbRT::LightBase>> m_lightList;
};

}
#endif
