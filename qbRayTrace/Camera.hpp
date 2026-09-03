#ifndef CAMERA_H
#define CAMERA_H

#include "./qbLinAlg/qbVector.h"
#include "Ray.hpp"

namespace qbRT
{
class Camera
{
public:
    //default constructor
    Camera();

    //functions to set camera parameters
    void SetPosition (const qbVector<double> &newPosition);
    void SetLookAt (const qbVector<double> &newLookAt);
    void SetUp (const qbVector<double> &upVector);
    void SetLength (double newLength);
    void SetHorzSize (double newSize);
    void SetAspect (double newAspect);

    //functions to return camera parameters
    qbVector<double> GetPosition();
    qbVector<double> GetLookAt();
    qbVector<double> GetUp();
    qbVector<double> GetU();
    qbVector<double> GetV();
    qbVector<double> GetScreenCenter();
    double GetLength();
    double GetHorzSize();
    double GetAspect();

    //function to generate a ray
    bool GenerateRay(float proScreenX, float proScreenY, qbRT::Ray &cameraRay);
    
    //function to update camera geometry
    void UpdateCameraGeometry();

private:
    qbVector<double> m_cameraPosition {3};
    qbVector<double> m_cameraLookAt {3};
    qbVector<double> m_cameraUp {3};
    double m_cameraLength;
    double m_cameraHorzSize;
    double m_cameraAspectRatio;

    qbVector<double> m_alignmentVector {3};
    qbVector<double> m_projectionScreenU {3};
    qbVector<double> m_projectionScreenV {3};
    qbVector<double> m_projectionScreenCenter {3};
};

}


#endif