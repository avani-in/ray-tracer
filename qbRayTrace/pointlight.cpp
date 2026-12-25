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
    double lightDist = (m_location - intPoint).norm();

    //offset the start point slightly along the normal to avoid self-intersection (shadow acne)
    qbVector<double> startPoint = intPoint + localNormal * 0.001;

    //cast a shadow ray toward the light
    qbRT::Ray shadowRay(startPoint, startPoint + lightDir);
    qbVector<double> shadowIntPoint(3);
    qbVector<double> shadowNormal(3);
    qbVector<double> shadowColor(3);

    bool inShadow = false;
    for (auto sceneObject : objectList)
    {
        if (sceneObject != currentObject)
        {
            bool shadowInt = sceneObject -> TestIntersections(shadowRay, shadowIntPoint, shadowNormal, shadowColor);
            if (shadowInt)
            {
                double shadowDist = (shadowIntPoint - startPoint).norm();
                if (shadowDist < lightDist)
                {
                    inShadow = true;
                    break;
                }
            }
        }
    }

    if (inShadow)
    {
        color = m_color;
        intensity = 0.0;
        return false;
    }

    //compute angle between local normal and light ray
    double angle = acos(qbVector<double>::dot(localNormal, lightDir));

    if (angle > 1.5708)
    {
        color = m_color;
        intensity = 0.0;
        return false;
    }
    else
    {
        color = m_color;
        intensity = m_intensity * (1.0 - (angle/1.5708));
        return true;
    }

}
