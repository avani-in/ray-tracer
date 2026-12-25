#include "objectbase.hpp"
#include <math.h>

#define EPSILON 1e-21f;

//Default constructor
qbRT::ObjectBase::ObjectBase()
{

}

//The destructor
qbRT::ObjectBase::~ObjectBase()
{

}

//Function to test for intersections
bool qbRT::ObjectBase::TestIntersections(const Ray &castRay, qbVector<double> &intPoint, qbVector<double> &localNormal, qbVector<double> &localColor)
{
    return false;
}

// Function to set the transform.
bool qbRT::ObjectBase::SetTransform(const qbRT::GTform &transform)
{
    m_transformMatrix = transform;
    return true;
}

//Function to test whether two floating-point numbers are close to being equal.
bool qbRT::ObjectBase::CloseEnough(const double f1, const double f2)
{
    return fabs(f1-f2) < EPSILON;
}