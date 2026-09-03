#ifndef OBJECTBASE_H
#define OBJECTBASE_H

#include "./qbLinAlg/qbVector.h"
#include "Ray.hpp"

namespace qbRT
{
class ObjectBase
{
public:
    //constructor and destructor
    ObjectBase();
    virtual ~ObjectBase();

    //function to test for intersections
    virtual bool TestIntersections(const Ray &castRay, qbVector<double> &intPoint, qbVector<double> &localNormal, qbVector<double> &localColor);

    //function to test whether two floating-point numbers are close to being equal.
    bool CloseEnough(const double f1, const double f2);

    //public member variables
    public:
    //the base color of the object
    qbVector<double> m_baseColor {3};

};

}




#endif