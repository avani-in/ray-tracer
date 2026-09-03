#include "objsphere.hpp"
#include <cmath>

//default constructor
qbRT::ObjSphere::ObjSphere()
{

}

//destructor
qbRT::ObjSphere::~ObjSphere()
{

}

//function to test for intersections
bool qbRT::ObjSphere::TestIntersections(const qbRT::Ray &castRay, qbVector<double> &intPoint, qbVector<double> &localNormal, qbVector<double> &localColor)
{
    //compute values of a,b, and c
    qbVector<double> vhat = castRay.m_lab;
    vhat.Normalize();

    /* Note that a is equal to squared magnitude of the direction of the cast ray. 
     As this will be a unit vector, we can conclude that the value of 'a' will always be 1. 
     a = 1.0; */

     //calculate b
     double b = 2.0 * qbVector<double>::dot(castRay.m_point1, vhat);

     //calculate c
     double c = qbVector<double>::dot(castRay.m_point1, castRay.m_point1) - 1.0;

     //test whether we actually have an intersection
     double intTest = (b*b) - 4.0 * c;

     if (intTest > 0.0)
     {
        double numSQRT = sqrtf(intTest);
        double t1 = (-b + numSQRT) / 2.0;
        double t2 = (-b - numSQRT) / 2.0;

        /* if either t1 or t2 are negative, then at least part of the object is behind 
        the camera so we will ignore it*/
        if ((t1 < 0.0 || (t2 < 0.0)))
        {
         return false;
        } 
        else
        {
         //determine which point of intersection was closest to the camera
         if (t1 < t2)
         {
            intPoint = castRay.m_point1 + (vhat * t1);
         }
         else
         {
            intPoint = castRay.m_point1 + (vhat * t2);
         }

         //compute local normal (easy for sphere at origin!)
         localNormal = intPoint;
         localNormal.Normalize();
        }
        return true;
     }
     else 
     {
        return false;
     }
}
