#include "GTransform.hpp"
#include <cmath>

qbRT::GTform::GTform()
{
	m_fwdTfm.SetToIdentity();
	m_bckTfm.SetToIdentity();
}

qbRT::GTform::~GTform()
{

}

qbRT::GTform::GTform(const qbMatrix44<double> &fwd, const qbMatrix44<double> &bck)
{
	m_fwdTfm = fwd;
	m_bckTfm = bck;
}

void qbRT::GTform::SetTransform(const qbVector<double> &translation,
                                const qbVector<double> &rotation,
                                const qbVector<double> &scale)
{
	// Build the individual matrices.
	qbMatrix44<double> translationMatrix;
	translationMatrix.SetToIdentity();
	translationMatrix.SetElement(0, 3, translation.GetElement(0));
	translationMatrix.SetElement(1, 3, translation.GetElement(1));
	translationMatrix.SetElement(2, 3, translation.GetElement(2));

	// Rotation matrices (Euler XYZ).
	double rx = rotation.GetElement(0);
	double ry = rotation.GetElement(1);
	double rz = rotation.GetElement(2);

	qbMatrix44<double> rotX;
	rotX.SetToIdentity();
	rotX.SetElement(1, 1, cos(rx));
	rotX.SetElement(1, 2, -sin(rx));
	rotX.SetElement(2, 1, sin(rx));
	rotX.SetElement(2, 2, cos(rx));

	qbMatrix44<double> rotY;
	rotY.SetToIdentity();
	rotY.SetElement(0, 0, cos(ry));
	rotY.SetElement(0, 2, sin(ry));
	rotY.SetElement(2, 0, -sin(ry));
	rotY.SetElement(2, 2, cos(ry));

	qbMatrix44<double> rotZ;
	rotZ.SetToIdentity();
	rotZ.SetElement(0, 0, cos(rz));
	rotZ.SetElement(0, 1, -sin(rz));
	rotZ.SetElement(1, 0, sin(rz));
	rotZ.SetElement(1, 1, cos(rz));

	qbMatrix44<double> rotationMatrix = rotX * rotY * rotZ;

	// Scale matrix.
	qbMatrix44<double> scaleMatrix;
	scaleMatrix.SetToIdentity();
	scaleMatrix.SetElement(0, 0, scale.GetElement(0));
	scaleMatrix.SetElement(1, 1, scale.GetElement(1));
	scaleMatrix.SetElement(2, 2, scale.GetElement(2));

	// Combine: forward = translation * rotation * scale
	m_fwdTfm = translationMatrix * rotationMatrix * scaleMatrix;

	// Backward = inverse of forward.
	m_bckTfm = m_fwdTfm;
	m_bckTfm.Inverse();
}

qbMatrix44<double> qbRT::GTform::GetForward() const
{
	return m_fwdTfm;
}

qbMatrix44<double> qbRT::GTform::GetBackward() const
{
	return m_bckTfm;
}

qbRT::Ray qbRT::GTform::Apply(const qbRT::Ray &inputRay, bool dirFlag) const
{
	// dirFlag: true = forward transform, false = backward transform.
	const qbMatrix44<double> &tfm = dirFlag ? m_fwdTfm : m_bckTfm;

	// Transform the ray origin (as a point, w=1).
	qbVector4<double> p1 {inputRay.m_point1.GetElement(0),
	                      inputRay.m_point1.GetElement(1),
	                      inputRay.m_point1.GetElement(2),
	                      1.0};

	// Transform the ray endpoint (as a point, w=1).
	qbVector4<double> p2 {inputRay.m_point2.GetElement(0),
	                      inputRay.m_point2.GetElement(1),
	                      inputRay.m_point2.GetElement(2),
	                      1.0};

	qbVector4<double> tp1 = tfm * p1;
	qbVector4<double> tp2 = tfm * p2;

	// Convert back to 3D vectors.
	qbVector<double> outP1 {std::vector<double> {tp1.m_v1, tp1.m_v2, tp1.m_v3}};
	qbVector<double> outP2 {std::vector<double> {tp2.m_v1, tp2.m_v2, tp2.m_v3}};

	return qbRT::Ray(outP1, outP2);
}

qbVector<double> qbRT::GTform::Apply(const qbVector<double> &inputVector, bool dirFlag) const
{
	const qbMatrix44<double> &tfm = dirFlag ? m_fwdTfm : m_bckTfm;

	// Treat as a point (w=1).
	qbVector4<double> tempInput {inputVector.GetElement(0),
	                             inputVector.GetElement(1),
	                             inputVector.GetElement(2),
	                             1.0};

	qbVector4<double> result = tfm * tempInput;

	return qbVector<double> {std::vector<double> {result.m_v1, result.m_v2, result.m_v3}};
}

qbVector<double> qbRT::GTform::ApplyNorm(const qbVector<double> &inputNormal) const
{
	// Normals transform by the transpose of the inverse (which is the transpose of the backward transform).
	qbMatrix44<double> normalTfm = m_bckTfm.Transpose();

	qbVector4<double> tempInput {inputNormal.GetElement(0),
	                             inputNormal.GetElement(1),
	                             inputNormal.GetElement(2),
	                             0.0}; // w=0 for directions

	qbVector4<double> result = normalTfm * tempInput;

	qbVector<double> output {std::vector<double> {result.m_v1, result.m_v2, result.m_v3}};
	output.Normalize();
	return output;
}

qbRT::GTform qbRT::GTform::operator* (const qbRT::GTform &rhs) const
{
	return qbRT::GTform(m_fwdTfm * rhs.m_fwdTfm,
	                    rhs.m_bckTfm * m_bckTfm);
}

qbRT::GTform qbRT::GTform::operator= (const qbRT::GTform &rhs)
{
	if (this != &rhs)
	{
		m_fwdTfm = rhs.m_fwdTfm;
		m_bckTfm = rhs.m_bckTfm;
	}
	return *this;
}
