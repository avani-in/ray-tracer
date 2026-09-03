#ifndef CAPP_H
#define CAPP_H

#include <SDL2/SDL.h>
#include "./qbRayTrace/qbImage.hpp"
#include "./qbRayTrace/Scene.hpp"
#include "./qbRayTrace/Camera.hpp"
#include "./qbRayTrace/qbLinAlg/qbVector.h"
class CApp
{
	public:
	CApp();

	int OnExecute();
	bool OnInit();
	void OnEvent(SDL_Event *event);
	void OnLoop();
	void OnRender();
	void OnExit();

	private:
	//prints vector to terminal
	void PrintVector(const qbVector<double> &inputVector);

	private:
	//An instance of the qbImage class to store the image
	qbImage m_image;
		
	//An instance of scene class
	qbRT::Scene m_scene;	

	//SDL2 stuff
	bool isRunning;
	SDL_Window *pWindow;
	SDL_Renderer *pRenderer;
};
	




#endif
