#ifndef QBIMAGE_H
#define QBIMAGE_H

#include <string>
#include <vector>
#include <SDL2/SDL.h>

class qbImage
{

public:
	// the constructor
	qbImage();


	// the destructor
	~qbImage();


	//function to initialize
	void Initialize(const int xSize, const int ySize, SDL_Renderer *pRenderer);

	//function to set color of a pixel
	void SetPixel(const int x, const int y, const double red, const double green, const double blue);

	//function to return the image for display
	void Display();

	//function to return the dimensions of the image
	int GetXSize();
	int GetYSize();

	//function to save the image to a BMP file
	bool SaveBMP(const std::string &filename);

private:
	Uint32 ConvertColor(const double red, const double green, const double blue);
	void InitTexture();

private:
	//Arrays to store image data
	std::vector<std::vector<double>> m_rChannel;
	std::vector<std::vector<double>> m_gChannel;
	std::vector<std::vector<double>> m_bChannel;

	//Store the dimensions of the image
	int m_xSize, m_ySize;

	//SDL2 stuff
	SDL_Renderer *m_pRenderer;
	SDL_Texture *m_pTexture;



};




#endif
