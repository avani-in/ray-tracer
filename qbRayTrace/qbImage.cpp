#include "qbImage.hpp"
#include <algorithm>
#include <cstdio>


//Default constructor
qbImage::qbImage()
{
	m_xSize = 0;
	m_ySize = 0;
	m_pTexture = NULL;
}

//Destructor
qbImage::~qbImage()
{
	if (m_pTexture != NULL)
		SDL_DestroyTexture(m_pTexture);
}

//Function to initialize
void qbImage::Initialize(const int xSize, const int ySize, SDL_Renderer *pRenderer)
{

	//Resize the image arrays
	m_rChannel.resize(xSize, std::vector<double>(ySize, 0.0));
	m_gChannel.resize(xSize, std::vector<double>(ySize, 0.0));	
	m_bChannel.resize(xSize, std::vector<double>(ySize, 0.0));

	//Store the dimensions
	m_xSize = xSize;
	m_ySize = ySize;

	//Store the pointer to the renderer
	m_pRenderer = pRenderer;

	//Initialize the texture
	InitTexture();
}

//Function to set pixels
void qbImage::SetPixel(const int x, const int y, const double red, const double green, const double blue){
	m_rChannel.at(x).at(y) = red;
	m_gChannel.at(x).at(y) = green;
	m_bChannel.at(x).at(y) = blue;
}

//Function to return dimensions of image
int qbImage::GetXSize()
{
	return m_xSize;
}
int qbImage::GetYSize()
{
	return m_ySize;
}

//Function to generate the display
void qbImage::Display()
{
	//Allocate memory for a pixel buffer
	Uint32 *tempPixels = new Uint32[m_xSize *m_ySize];

	//Clear the pixel buffer
	memset(tempPixels, 0, m_xSize * m_ySize * sizeof(Uint32));

	for (int x=0; x<m_xSize; ++x)
	{
		for (int y=0; y<m_ySize; ++y)
		{
			tempPixels[(y*m_xSize)+x] = ConvertColor(m_rChannel.at(x).at(y), m_gChannel.at(x).at(y), m_bChannel.at(x).at(y));
		}
	}

//Update the texture with the pixel buffer
SDL_UpdateTexture(m_pTexture, NULL, tempPixels, m_xSize*sizeof(Uint32));

//Delete the pixel buffer
delete[] tempPixels;

//Copy the texture to the renderer
SDL_Rect srcRect, bounds;

//Copy the texture to the renderer
srcRect.x=0;
srcRect.y =0;
srcRect.w = m_xSize;
srcRect.h = m_ySize;
bounds = srcRect;
SDL_RenderCopy(m_pRenderer, m_pTexture, &srcRect, &bounds);

}	

//Function to initialize the texture
void qbImage::InitTexture()
{
	//Initialize the texture
	Uint32 rmask, gmask, bmask, amask;

	#if SDL_BYTEORDER == SDL_BIG_ENDIAN
		rmask = 0xff000000;
		gmask = 0x00ff0000;
		bmask = 0x0000ff00;
		amask = 0x000000ff;
	#else
		rmask = 0x000000ff;
		gmask = 0x0000ff00;
		bmask = 0x00ff0000;
		amask = 0xff000000;
	#endif

	//Delete any previously created texture
	if (m_pTexture != NULL)
		SDL_DestroyTexture(m_pTexture);

	//Create the texture that will store the image
	SDL_Surface *tempSurface = SDL_CreateRGBSurface(0, m_xSize, m_ySize, 32, rmask, gmask, bmask, amask);
	m_pTexture = SDL_CreateTextureFromSurface(m_pRenderer, tempSurface);		
	SDL_FreeSurface(tempSurface);
}

//Function to save the image to a BMP file
bool qbImage::SaveBMP(const std::string &filename)
{
	// BMP file format: header (14 bytes) + info header (40 bytes) + pixel data
	int rowSize = ((3 * m_xSize + 3) / 4) * 4; // rows padded to 4-byte boundary
	int dataSize = rowSize * m_ySize;
	int fileSize = 54 + dataSize;

	// BMP file header (14 bytes)
	unsigned char fileHeader[14] = {
		'B', 'M',                              // signature
		0, 0, 0, 0,                            // file size (filled below)
		0, 0, 0, 0,                            // reserved
		54, 0, 0, 0                            // pixel data offset
	};
	fileHeader[2] = (unsigned char)(fileSize);
	fileHeader[3] = (unsigned char)(fileSize >> 8);
	fileHeader[4] = (unsigned char)(fileSize >> 16);
	fileHeader[5] = (unsigned char)(fileSize >> 24);

	// BMP info header (40 bytes)
	unsigned char infoHeader[40] = {0};
	infoHeader[0] = 40;                        // header size
	infoHeader[4]  = (unsigned char)(m_xSize);
	infoHeader[5]  = (unsigned char)(m_xSize >> 8);
	infoHeader[6]  = (unsigned char)(m_xSize >> 16);
	infoHeader[7]  = (unsigned char)(m_xSize >> 24);
	infoHeader[8]  = (unsigned char)(m_ySize);
	infoHeader[9]  = (unsigned char)(m_ySize >> 8);
	infoHeader[10] = (unsigned char)(m_ySize >> 16);
	infoHeader[11] = (unsigned char)(m_ySize >> 24);
	infoHeader[12] = 1;                        // color planes
	infoHeader[14] = 24;                       // bits per pixel

	FILE *f = fopen(filename.c_str(), "wb");
	if (!f) return false;

	fwrite(fileHeader, 1, 14, f);
	fwrite(infoHeader, 1, 40, f);

	// Write pixel data (BMP is bottom-up, BGR order)
	unsigned char *row = new unsigned char[rowSize];
	for (int y = m_ySize - 1; y >= 0; --y)
	{
		memset(row, 0, rowSize);
		for (int x = 0; x < m_xSize; ++x)
		{
			unsigned char r = static_cast<unsigned char>(std::min(std::max(m_rChannel.at(x).at(y), 0.0), 255.0));
			unsigned char g = static_cast<unsigned char>(std::min(std::max(m_gChannel.at(x).at(y), 0.0), 255.0));
			unsigned char b = static_cast<unsigned char>(std::min(std::max(m_bChannel.at(x).at(y), 0.0), 255.0));
			row[x * 3 + 0] = b;
			row[x * 3 + 1] = g;
			row[x * 3 + 2] = r;
		}
		fwrite(row, 1, rowSize, f);
	}

	delete[] row;
	fclose(f);
	return true;
}

//Function to convert colors to Unint32
Uint32 qbImage::ConvertColor(const double red, const double green, const double blue)
{
	//Convert colors to unsigned integers
	unsigned char r = static_cast<unsigned char>(red);
	unsigned char g = static_cast<unsigned char>(green);
	unsigned char b = static_cast<unsigned char>(blue);

	#if SDL_BYTEORDER == SDL_BIG_ENDIAN
		Uint32 pixelColor = (r<<24) + (g<<16) +(b<<8)+255;
	#else
		Uint32 pixelColor = (255u<<24) + (b<<16) + (g<<8) + r;
	#endif

	return pixelColor;
}



