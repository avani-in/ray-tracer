#include "CApp.h"
#include "./qbRayTrace/qbLinAlg/qbVector.h"

//The constructor (default)
CApp::CApp()
{
	isRunning = true;
	pWindow = NULL;
	pRenderer = NULL;
}


bool CApp::OnInit()
{
	if (SDL_Init(SDL_INIT_EVERYTHING)<0)
	{ 
		return false;
	}

	pWindow = SDL_CreateWindow("qbRayTracer", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 1280, 720, SDL_WINDOW_SHOWN);

	if (pWindow != NULL)
	{
		pRenderer = SDL_CreateRenderer(pWindow, -1, 0);
		
		//Initialize the qbImage instance
		m_image.Initialize(1280, 720, pRenderer);

		//Set background color to white
		SDL_SetRenderDrawColor(pRenderer, 255, 255, 255, 255);
		SDL_RenderClear(pRenderer);

		//Render scene
		m_scene.Render(m_image);

		//Display image
		m_image.Display();

		//Show result
		SDL_RenderPresent(pRenderer);

		//Auto-save the rendered image
		m_image.SaveBMP("output.bmp");
		std::cout << "Image saved to output.bmp" << std::endl;

	}
	else
	{
		return false;
	}
		return true;
}

int CApp::OnExecute()
{
SDL_Event event;

if (OnInit() == false)
{ return -1;}

while (isRunning)
{ while (SDL_PollEvent(&event) != 0)
	{ OnEvent(&event); }
OnLoop();
OnRender();
}

OnExit();
return 0;
}

void CApp::OnEvent(SDL_Event *event)
{
	if (event->type == SDL_QUIT)
	{
		isRunning = false;
	}
	else if (event->type == SDL_KEYDOWN)
	{
		if (event->key.keysym.sym == SDLK_s)
		{
			m_image.SaveBMP("output.bmp");
			std::cout << "Image saved to output.bmp" << std::endl;
		}
	}
}

void CApp::OnLoop()
{


}


void CApp::OnRender()
{
/* Set background color to white.
SDL_SetRenderDrawColor(pRenderer, 255, 255, 255, 255);
SDL_RenderClear(pRenderer);

Render the scene
m_scene.Render(m_image);

Display the image
m_image.Display();

Show the result.
SDL_RenderPresent(pRenderer);
*/
}

void CApp::OnExit()
{
//Tidy up SDL3 stuff.
SDL_DestroyRenderer(pRenderer);
SDL_DestroyWindow(pWindow);
pWindow = NULL;
SDL_Quit();
}


//PRIVATE FUNCTIONS
void CApp::PrintVector(const qbVector<double> &inputVector)
{
int nRows = inputVector.GetNumDims();
for (int row=0; row<nRows; ++row)
{
	std::cout << std::fixed << std::setprecision(3) << inputVector.GetElement(row) << std::endl;
}
}