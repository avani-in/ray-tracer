#include "TextureBase.hpp"

qbRT::Texture::TextureBase::TextureBase()
{

}

qbRT::Texture::TextureBase::~TextureBase()
{

}

qbVector<double> qbRT::Texture::TextureBase::GetColor(const qbVector<double> &uvCoords)
{
	return qbVector<double>{std::vector<double>{1.0, 1.0, 1.0}};
}
