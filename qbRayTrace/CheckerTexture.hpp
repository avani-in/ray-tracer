#ifndef CHECKERTEXTURE_H
#define CHECKERTEXTURE_H

#include "TextureBase.hpp"

namespace qbRT
{
namespace Texture
{

class CheckerTexture : public TextureBase
{
public:
	CheckerTexture();
	virtual ~CheckerTexture() override;

	virtual qbVector<double> GetColor(const qbVector<double> &uvCoords) override;

public:
	qbVector<double> m_color1 {std::vector<double>{1.0, 1.0, 1.0}};
	qbVector<double> m_color2 {std::vector<double>{0.2, 0.2, 0.2}};
};

}
}

#endif
