#ifndef OBJECTBASE_H
#define OBJECTBASE_H

#include <memory>
#include "./qbLinAlg/qbVector.h"
#include "Ray.hpp"
#include "GTransform.hpp"

namespace qbRT
{

// Forward declaration to avoid circular include.
class MaterialBase;

class ObjectBase
{
public:
    //constructor and destructor
    ObjectBase();
    virtual ~ObjectBase();

    //function to test for intersections
    virtual bool TestIntersections(const Ray &castRay, qbVector<double> &intPoint, qbVector<double> &localNormal, qbVector<double> &localColor);

    // UV coordinates from the last intersection (set by TestIntersections).
    qbVector<double> m_uvCoords {std::vector<double>{0.0, 0.0}};

    //function to test whether two floating-point numbers are close to being equal.
    bool CloseEnough(const double f1, const double f2);

    // Set the transform for this object.
    bool SetTransform(const qbRT::GTform &transform);

    //public member variables
    public:
    //the base color of the object
    qbVector<double> m_baseColor {3};

    //the geometric transform applied to this object
    qbRT::GTform m_transformMatrix;

    //the material assigned to this object
    std::shared_ptr<qbRT::MaterialBase> m_pMaterial;

};

}




#endif