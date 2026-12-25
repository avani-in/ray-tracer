#ifndef OBJCYLINDER_H
#define OBJCYLINDER_H

#include "objectbase.hpp"

namespace qbRT
{

class ObjCylinder : public ObjectBase
{
public:
	ObjCylinder();
	virtual ~ObjCylinder() override;
	virtual bool TestIntersections(const qbRT::Ray &castRay, qbVector<double> &intPoint, qbVector<double> &localNormal, qbVector<double> &localColor) override;

private:

};

}

#endif
