#ifndef OBJSPHERE_H
#define OBJSPHERE_H

#include "objectbase.hpp"

namespace qbRT
{

class ObjSphere : public ObjectBase
{
    public:
    //default constructor- note that this will define a unit sphere at origin
    ObjSphere();

    //override destructor
    virtual ~ObjSphere() override;

    //override function to test for intersections
    virtual bool TestIntersections(const qbRT::Ray &castRay, qbVector<double> &intPoint, qbVector<double> &localNormal, qbVector<double> &localColor) override;

    private:


};

}

#endif