#include "pointlight.hpp"

//default constructor
qbRT::PointLight::PointLight()
{
    m_color = qbVector<double> {std::vector<double> {1.0, 1.0, 1.0}};
    m_intensity = 1.0;
}

//destructor
qbRT::PointLight::~PointLight()
{
   
}

// function to compute illumination
bool qbRT::PointLight::ComputeIllumination (const qbVector<double> &intPoint, const qbVector<double> &localNormal, const std::vector<std::shared_ptr<qbRT::ObjectBase>> &objectList, const std::shared_ptr<qbRT::ObjectBase> &currentObject, qbVector<double> &color, double &intensity)
{
    //construct a vector pointing from intersection point to light
    qbVector<double> lightDir = (m_location - intPoint).Normalized();

    //compute a starting point
    qbVector<double> startPoint = intPoint;

    //compute angle between local normal and light ray
    //note that we assume localNormal is unit vector
    double angle = acos(qbVector<double>::dot(localNormal, lightDir));

    //if the normal is pointing away from the light, then we have no illumination
    if (angle > 1.5708)
    {
        //no illumination
        color = m_color;
        intensity = 0.0;
        return false;
    }
    else
    {
        //we do have illumination
        color = m_color;
        intensity = m_intensity * (1.0 - (angle/1.5708));
        return true;
    }

}
