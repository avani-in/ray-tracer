#ifndef TEXTUREBASE_H
#define TEXTUREBASE_H

#include "./qbLinAlg/qbVector.h"

namespace qbRT
{
namespace Texture
{

class TextureBase
{
public:
	TextureBase();
	virtual ~TextureBase();

	// Return the color at the given UV coordinates.
	virtual qbVector<double> GetColor(const qbVector<double> &uvCoords);

public:
	// Transform applied to UV coordinates (scale, offset).
	qbVector<double> m_uvScale {std::vector<double>{1.0, 1.0}};
	qbVector<double> m_uvOffset {std::vector<double>{0.0, 0.0}};
};

}
}

#endif
