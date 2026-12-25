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
    // Transform the ray into local (object) space using the backward transform.
    qbRT::Ray bckRay = m_transformMatrix.Apply(castRay, false);

    // Compute values of a, b, and c using the local-space ray.
    qbVector<double> vhat = bckRay.m_lab;
    vhat.Normalize();

    // a = 1.0 (unit direction vector)
    double b = 2.0 * qbVector<double>::dot(bckRay.m_point1, vhat);
    double c = qbVector<double>::dot(bckRay.m_point1, bckRay.m_point1) - 1.0;

    double intTest = (b*b) - 4.0 * c;

    if (intTest > 0.0)
    {
        double numSQRT = sqrtf(intTest);
        double t1 = (-b + numSQRT) / 2.0;
        double t2 = (-b - numSQRT) / 2.0;

        if (t1 < 0.0 || t2 < 0.0)
        {
            return false;
        }
        else
        {
            // Determine closest intersection in local space.
            qbVector<double> poi;
            if (t1 < t2)
                poi = bckRay.m_point1 + (vhat * t1);
            else
                poi = bckRay.m_point1 + (vhat * t2);

            // Transform the intersection point back to world space.
            intPoint = m_transformMatrix.Apply(poi, true);

            // Compute the local normal in local space (for a unit sphere, it's the point itself).
            qbVector<double> objNormal = poi;
            objNormal.Normalize();

            // Transform the normal to world space.
            localNormal = m_transformMatrix.ApplyNorm(objNormal);
            localNormal.Normalize();

            // Compute UV coordinates (spherical mapping on the local-space point).
            double x = poi.GetElement(0);
            double y = poi.GetElement(1);
            double z = poi.GetElement(2);
            double u = 0.5 + atan2(y, x) / (2.0 * M_PI);
            double v = 0.5 - asin(z) / M_PI;
            m_uvCoords.SetElement(0, u);
            m_uvCoords.SetElement(1, v);

            // Return the base color.
            localColor = m_baseColor;
        }
        return true;
    }
    else
    {
        return false;
    }
}
