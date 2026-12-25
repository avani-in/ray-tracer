#include "objplane.hpp"
#include <cmath>

qbRT::ObjPlane::ObjPlane()
{

}

qbRT::ObjPlane::~ObjPlane()
{

}

bool qbRT::ObjPlane::TestIntersections(const qbRT::Ray &castRay, qbVector<double> &intPoint, qbVector<double> &localNormal, qbVector<double> &localColor)
{
	// Transform the ray into local space.
	qbRT::Ray bckRay = m_transformMatrix.Apply(castRay, false);

	// The plane is the XY plane at z=0 in local space.
	// Extract the z components of the ray.
	qbVector<double> k = bckRay.m_lab;
	k.Normalize();

	// Check if the ray is parallel to the plane (k_z ~ 0).
	if (std::abs(k.GetElement(2)) < 1e-21)
		return false;

	// Compute t for the intersection with z=0.
	double t = -bckRay.m_point1.GetElement(2) / k.GetElement(2);

	// If t is negative, the intersection is behind the camera.
	if (t < 0.0)
		return false;

	// Compute the intersection point in local space.
	double u = bckRay.m_point1.GetElement(0) + (k.GetElement(0) * t);
	double v = bckRay.m_point1.GetElement(1) + (k.GetElement(1) * t);

	// Check if the intersection is within the plane bounds (unit square).
	if (std::abs(u) > 1.0 || std::abs(v) > 1.0)
		return false;

	// Transform the intersection point back to world space.
	qbVector<double> poi {std::vector<double>{u, v, 0.0}};
	intPoint = m_transformMatrix.Apply(poi, true);

	// The normal in local space is always (0, 0, 1) for the XY plane.
	qbVector<double> localOrigin {std::vector<double>{0.0, 0.0, 0.0}};
	qbVector<double> normalEnd {std::vector<double>{0.0, 0.0, -1.0}};
	qbVector<double> globalOrigin = m_transformMatrix.Apply(localOrigin, true);
	localNormal = m_transformMatrix.Apply(normalEnd, true) - globalOrigin;
	localNormal.Normalize();

	// UV coordinates: map local [-1,1] to [0,1].
	m_uvCoords.SetElement(0, (u + 1.0) * 0.5);
	m_uvCoords.SetElement(1, (v + 1.0) * 0.5);

	localColor = m_baseColor;
	return true;
}
