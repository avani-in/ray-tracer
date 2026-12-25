#ifndef GTRANSFORM_H
#define GTRANSFORM_H

#include "./qbLinAlg/qbMatrix44.hpp"
#include "./qbLinAlg/qbVector.h"
#include "Ray.hpp"

namespace qbRT
{
class GTform
{
public:
	GTform();
	~GTform();

	// Construct from forward and backward transforms directly.
	GTform(const qbMatrix44<double> &fwd, const qbMatrix44<double> &bck);

	// Set transform from translation, rotation (Euler XYZ in radians), and scale vectors.
	void SetTransform(const qbVector<double> &translation,
	                  const qbVector<double> &rotation,
	                  const qbVector<double> &scale);

	// Get the forward and backward transforms.
	qbMatrix44<double> GetForward() const;
	qbMatrix44<double> GetBackward() const;

	// Apply transform to a ray.
	qbRT::Ray Apply(const qbRT::Ray &inputRay, bool dirFlag) const;

	// Apply transform to a vector (as a point, w=1).
	qbVector<double> Apply(const qbVector<double> &inputVector, bool dirFlag) const;

	// Apply transform to a normal (uses transpose of inverse).
	qbVector<double> ApplyNorm(const qbVector<double> &inputNormal) const;

	// Overload operators.
	GTform operator* (const GTform &rhs) const;
	GTform operator= (const GTform &rhs);

private:
	qbMatrix44<double> m_fwdTfm;
	qbMatrix44<double> m_bckTfm;
};
}

#endif
