#include "Camera.hpp"
#include "Ray.hpp"
#include <math.h>


qbRT::Camera::Camera()
{
    //default constructor
    m_cameraPosition = qbVector<double> {std::vector<double> {0.0, -10.0, 0.0}};
    m_cameraLookAt = qbVector<double> {std::vector<double> {0.0, 0.0, 0.0}};
    m_cameraUp = qbVector<double> {std::vector<double> {0.0, 0.0, 1.0}};
    m_cameraLength = 1.0;
    m_cameraHorzSize = 1.0;
    m_cameraAspectRatio = 1.0;
}

void qbRT::Camera::SetPosition(const qbVector<double> &newPosition)
{
    m_cameraPosition = newPosition;
}

void qbRT::Camera::SetLookAt(const qbVector<double> &newLookAt)
{
    m_cameraLookAt = newLookAt;
}

void qbRT::Camera::SetUp(const qbVector<double> &upVector)
{
    m_cameraUp = upVector;
}

void qbRT::Camera::SetLength(double newLength)
{
    m_cameraLength = newLength;
}

void qbRT::Camera::SetHorzSize(double newHorzSize)
{
    m_cameraHorzSize = newHorzSize;
}

void qbRT::Camera::SetAspect(double newAspect)
{
    m_cameraAspectRatio = newAspect;
}

//method to return position of camera
qbVector<double> qbRT::Camera::GetPosition()
{
    return m_cameraPosition;
}

//method to return LookAt of camera
qbVector<double> qbRT::Camera::GetLookAt()
{
    return m_cameraLookAt;
}

//method to return up vector of camera
qbVector<double> qbRT::Camera::GetUp()
{
    return m_cameraUp;
}

//method to return length of camera
double qbRT::Camera::GetLength()
{
    return m_cameraLength;
}

//method to return horizontal size
double qbRT::Camera::GetHorzSize()
{
    return m_cameraHorzSize;
}

//method to return camera aspect ratio
double qbRT::Camera::GetAspect()
{
    return m_cameraAspectRatio;
}

//method to return U vector
qbVector<double> qbRT::Camera::GetU()
{
    return m_projectionScreenU;
}

//method to return V vector
qbVector<double> qbRT::Camera::GetV()
{
    return m_projectionScreenV;
}

//method to return the projection screen center
qbVector<double> qbRT::Camera::GetScreenCenter()
{
    return m_projectionScreenCenter;
}

//function to compute camera geometry
void qbRT::Camera::UpdateCameraGeometry()
{
    //first compute vector from camera position to Lookat position
    m_alignmentVector = m_cameraLookAt - m_cameraPosition;
    m_alignmentVector.Normalize();

    //second, compute U and V vectors
    m_projectionScreenU = qbVector<double>::cross(m_alignmentVector, m_cameraUp);
    m_projectionScreenU.Normalize();
    m_projectionScreenV = qbVector<double>::cross(m_projectionScreenU, m_alignmentVector);
    m_projectionScreenV.Normalize();

    //thirdly, compute position of center point of screen
    m_projectionScreenCenter = m_cameraPosition + (m_cameraLength * m_alignmentVector);

    //modify U and V vectors to match size and aspect ratio
    m_projectionScreenU = m_projectionScreenU * m_cameraHorzSize;
    m_projectionScreenV = m_projectionScreenV * (m_cameraHorzSize/m_cameraAspectRatio);
}

bool qbRT::Camera::GenerateRay(float proScreenX, float proScreenY, qbRT::Ray &cameraRay)
{
    //compute location of the screen point in world coordinates
    qbVector<double> screenWorldPart1 = m_projectionScreenCenter + (m_projectionScreenU * proScreenX);
    qbVector<double> screenWorldCoordinate = screenWorldPart1 + (m_projectionScreenV * proScreenY);

    //use this point along with the camera position to compute ray
    cameraRay.m_point1 = m_cameraPosition;
    cameraRay.m_point2 = screenWorldCoordinate;
    cameraRay.m_lab = screenWorldCoordinate - m_cameraPosition;

    return true;

}