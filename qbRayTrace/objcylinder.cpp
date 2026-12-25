#include "objcylinder.hpp"
#include <cmath>

qbRT::ObjCylinder::ObjCylinder()
{

}

qbRT::ObjCylinder::~ObjCylinder()
{

}

bool qbRT::ObjCylinder::TestIntersections(const qbRT::Ray &castRay, qbVector<double> &intPoint, qbVector<double> &localNormal, qbVector<double> &localColor)
{
	// Transform the ray into local space.
	qbRT::Ray bckRay = m_transformMatrix.Apply(castRay, false);

	// The cylinder is a unit cylinder along the Z axis: x^2 + y^2 = 1, z in [-1, 1].
	qbVector<double> d = bckRay.m_lab;
	d.Normalize();
	qbVector<double> o = bckRay.m_point1;

	double ox = o.GetElement(0);
	double oy = o.GetElement(1);
	double oz = o.GetElement(2);
	double dx = d.GetElement(0);
	double dy = d.GetElement(1);
	double dz = d.GetElement(2);

	// --- Test barrel (x^2 + y^2 = 1) ---
	double a = dx*dx + dy*dy;
	double b = 2.0 * (ox*dx + oy*dy);
	double c = ox*ox + oy*oy - 1.0;

	double tBarrel = 1e10;
	qbVector<double> barrelPoi(3);
	qbVector<double> barrelNormal(3);
	bool barrelHit = false;

	double disc = b*b - 4.0*a*c;
	if (disc > 0.0 && a > 1e-21)
	{
		double sqrtDisc = sqrt(disc);
		double t1 = (-b - sqrtDisc) / (2.0 * a);
		double t2 = (-b + sqrtDisc) / (2.0 * a);

		// Check t1 first (closer hit).
		for (double t : {t1, t2})
		{
			if (t > 0.0)
			{
				double z = oz + dz * t;
				if (z >= -1.0 && z <= 1.0)
				{
					tBarrel = t;
					double px = ox + dx * t;
					double py = oy + dy * t;
					barrelPoi = qbVector<double>{std::vector<double>{px, py, z}};
					barrelNormal = qbVector<double>{std::vector<double>{px, py, 0.0}};
					barrelNormal.Normalize();
					barrelHit = true;
					break;
				}
			}
		}
	}

	// --- Test caps (z = -1 and z = +1) ---
	double tCap = 1e10;
	qbVector<double> capPoi(3);
	qbVector<double> capNormal(3);
	bool capHit = false;

	if (std::abs(dz) > 1e-21)
	{
		// Bottom cap (z = -1)
		double tBot = (-1.0 - oz) / dz;
		if (tBot > 0.0)
		{
			double bx = ox + dx * tBot;
			double by = oy + dy * tBot;
			if (bx*bx + by*by <= 1.0)
			{
				tCap = tBot;
				capPoi = qbVector<double>{std::vector<double>{bx, by, -1.0}};
				capNormal = qbVector<double>{std::vector<double>{0.0, 0.0, -1.0}};
				capHit = true;
			}
		}

		// Top cap (z = +1)
		double tTop = (1.0 - oz) / dz;
		if (tTop > 0.0 && tTop < tCap)
		{
			double tx = ox + dx * tTop;
			double ty = oy + dy * tTop;
			if (tx*tx + ty*ty <= 1.0)
			{
				tCap = tTop;
				capPoi = qbVector<double>{std::vector<double>{tx, ty, 1.0}};
				capNormal = qbVector<double>{std::vector<double>{0.0, 0.0, 1.0}};
				capHit = true;
			}
		}
	}

	// --- Pick the closest hit ---
	if (!barrelHit && !capHit)
		return false;

	qbVector<double> poi(3);
	qbVector<double> norm(3);

	if (barrelHit && (!capHit || tBarrel < tCap))
	{
		poi = barrelPoi;
		norm = barrelNormal;
	}
	else
	{
		poi = capPoi;
		norm = capNormal;
	}

	// Transform results back to world space.
	intPoint = m_transformMatrix.Apply(poi, true);
	localNormal = m_transformMatrix.ApplyNorm(norm);
	localNormal.Normalize();
	localColor = m_baseColor;
	return true;
}
