#include "Scene.hpp"
#include <algorithm>
#include <limits>
#include <chrono>
#include <iostream>
#include <iomanip>
#include <thread>
#include <atomic>

//constructor
qbRT::Scene::Scene()
{
	// Camera: slightly elevated, angled to show the floor and all objects.
	m_camera.SetPosition (qbVector<double>{std::vector<double> {3.0, -10.0, -3.0}});
	m_camera.SetLookAt (qbVector<double>{std::vector<double> {0.0, 0.0, 0.0}});
	m_camera.SetUp (qbVector<double>{std::vector<double> {0.0, 0.0, 1.0}});
	m_camera.SetHorzSize(0.35);
	m_camera.SetAspect(16.0/9.0);
	m_camera.UpdateCameraGeometry();

	// === TEXTURES ===

	auto floorTexture = std::make_shared<qbRT::Texture::CheckerTexture>();
	floorTexture -> m_color1 = qbVector<double> {std::vector<double> {0.9, 0.9, 0.9}};
	floorTexture -> m_color2 = qbVector<double> {std::vector<double> {0.15, 0.15, 0.15}};
	floorTexture -> m_uvScale = qbVector<double> {std::vector<double> {16.0, 16.0}};

	// === MATERIALS ===

	// Floor: checkerboard, slightly reflective
	auto floorMat = std::make_shared<qbRT::SimpleMaterial>();
	floorMat -> m_baseColor = qbVector<double> {std::vector<double> {0.5, 0.5, 0.5}};
	floorMat -> m_ka = 0.15;
	floorMat -> m_kd = 0.7;
	floorMat -> m_ks = 0.15;
	floorMat -> m_shininess = 8.0;
	floorMat -> m_reflectivity = 0.1;
	floorMat -> m_pTexture = floorTexture;

	// Chrome mirror
	auto mirrorMat = std::make_shared<qbRT::SimpleMaterial>();
	mirrorMat -> m_baseColor = qbVector<double> {std::vector<double> {0.9, 0.9, 0.9}};
	mirrorMat -> m_ka = 0.05;
	mirrorMat -> m_kd = 0.1;
	mirrorMat -> m_ks = 0.8;
	mirrorMat -> m_shininess = 256.0;
	mirrorMat -> m_reflectivity = 0.9;

	// Glass
	auto glassMat = std::make_shared<qbRT::SimpleMaterial>();
	glassMat -> m_baseColor = qbVector<double> {std::vector<double> {0.9, 0.9, 1.0}};
	glassMat -> m_ka = 0.0;
	glassMat -> m_kd = 0.05;
	glassMat -> m_ks = 0.9;
	glassMat -> m_shininess = 256.0;
	glassMat -> m_transparency = 0.95;
	glassMat -> m_ior = 1.5;

	// Deep blue matte
	auto blueMat = std::make_shared<qbRT::SimpleMaterial>();
	blueMat -> m_baseColor = qbVector<double> {std::vector<double> {0.15, 0.35, 0.8}};
	blueMat -> m_ka = 0.1;
	blueMat -> m_kd = 0.7;
	blueMat -> m_ks = 0.3;
	blueMat -> m_shininess = 32.0;

	// Rich red, glossy
	auto redMat = std::make_shared<qbRT::SimpleMaterial>();
	redMat -> m_baseColor = qbVector<double> {std::vector<double> {0.85, 0.1, 0.1}};
	redMat -> m_ka = 0.1;
	redMat -> m_kd = 0.5;
	redMat -> m_ks = 0.5;
	redMat -> m_shininess = 64.0;

	// Emerald green
	auto greenMat = std::make_shared<qbRT::SimpleMaterial>();
	greenMat -> m_baseColor = qbVector<double> {std::vector<double> {0.1, 0.7, 0.2}};
	greenMat -> m_ka = 0.1;
	greenMat -> m_kd = 0.6;
	greenMat -> m_ks = 0.3;
	greenMat -> m_shininess = 24.0;

	// Gold cylinder
	auto goldMat = std::make_shared<qbRT::SimpleMaterial>();
	goldMat -> m_baseColor = qbVector<double> {std::vector<double> {0.85, 0.65, 0.13}};
	goldMat -> m_ka = 0.1;
	goldMat -> m_kd = 0.4;
	goldMat -> m_ks = 0.6;
	goldMat -> m_shininess = 96.0;
	goldMat -> m_reflectivity = 0.3;

	// Purple cylinder
	auto purpleMat = std::make_shared<qbRT::SimpleMaterial>();
	purpleMat -> m_baseColor = qbVector<double> {std::vector<double> {0.5, 0.15, 0.7}};
	purpleMat -> m_ka = 0.1;
	purpleMat -> m_kd = 0.6;
	purpleMat -> m_ks = 0.4;
	purpleMat -> m_shininess = 32.0;

	// === OBJECTS ===

	// Floor: large checkerboard plane
	m_objectList.push_back(std::make_shared<qbRT::ObjPlane> (qbRT::ObjPlane()));
	m_objectList.back() -> m_pMaterial = floorMat;
	qbRT::GTform floorTfm;
	floorTfm.SetTransform(
		qbVector<double>{std::vector<double>{0.0, 0.0, 0.75}},
		qbVector<double>{std::vector<double>{0.0, 0.0, 0.0}},
		qbVector<double>{std::vector<double>{16.0, 16.0, 1.0}});
	m_objectList.back() -> SetTransform(floorTfm);

	// Center: large chrome mirror sphere (the hero object)
	m_objectList.push_back(std::make_shared<qbRT::ObjSphere> (qbRT::ObjSphere()));
	m_objectList.back() -> m_pMaterial = mirrorMat;
	qbRT::GTform mirrorSphereTfm;
	mirrorSphereTfm.SetTransform(
		qbVector<double>{std::vector<double>{0.0, 0.0, -0.1}},
		qbVector<double>{std::vector<double>{0.0, 0.0, 0.0}},
		qbVector<double>{std::vector<double>{0.85, 0.85, 0.85}});
	m_objectList.back() -> SetTransform(mirrorSphereTfm);

	// Left: glass sphere
	m_objectList.push_back(std::make_shared<qbRT::ObjSphere> (qbRT::ObjSphere()));
	m_objectList.back() -> m_pMaterial = glassMat;
	qbRT::GTform glassSphereTfm;
	glassSphereTfm.SetTransform(
		qbVector<double>{std::vector<double>{-2.0, -0.5, 0.1}},
		qbVector<double>{std::vector<double>{0.0, 0.0, 0.0}},
		qbVector<double>{std::vector<double>{0.65, 0.65, 0.65}});
	m_objectList.back() -> SetTransform(glassSphereTfm);

	// Right: red glossy sphere
	m_objectList.push_back(std::make_shared<qbRT::ObjSphere> (qbRT::ObjSphere()));
	m_objectList.back() -> m_pMaterial = redMat;
	qbRT::GTform redSphereTfm;
	redSphereTfm.SetTransform(
		qbVector<double>{std::vector<double>{1.8, -1.0, 0.25}},
		qbVector<double>{std::vector<double>{0.0, 0.0, 0.0}},
		qbVector<double>{std::vector<double>{0.5, 0.5, 0.5}});
	m_objectList.back() -> SetTransform(redSphereTfm);

	// Back-left: blue matte sphere
	m_objectList.push_back(std::make_shared<qbRT::ObjSphere> (qbRT::ObjSphere()));
	m_objectList.back() -> m_pMaterial = blueMat;
	qbRT::GTform blueSphereTfm;
	blueSphereTfm.SetTransform(
		qbVector<double>{std::vector<double>{-1.0, 2.0, 0.15}},
		qbVector<double>{std::vector<double>{0.0, 0.0, 0.0}},
		qbVector<double>{std::vector<double>{0.6, 0.6, 0.6}});
	m_objectList.back() -> SetTransform(blueSphereTfm);

	// Back-right: small green sphere
	m_objectList.push_back(std::make_shared<qbRT::ObjSphere> (qbRT::ObjSphere()));
	m_objectList.back() -> m_pMaterial = greenMat;
	qbRT::GTform greenSphereTfm;
	greenSphereTfm.SetTransform(
		qbVector<double>{std::vector<double>{2.5, 1.5, 0.4}},
		qbVector<double>{std::vector<double>{0.0, 0.0, 0.0}},
		qbVector<double>{std::vector<double>{0.35, 0.35, 0.35}});
	m_objectList.back() -> SetTransform(greenSphereTfm);

	// Gold cylinder, standing upright behind the mirror sphere
	m_objectList.push_back(std::make_shared<qbRT::ObjCylinder> (qbRT::ObjCylinder()));
	m_objectList.back() -> m_pMaterial = goldMat;
	qbRT::GTform goldCylTfm;
	goldCylTfm.SetTransform(
		qbVector<double>{std::vector<double>{1.0, 2.0, 0.0}},
		qbVector<double>{std::vector<double>{0.0, 0.0, 0.0}},
		qbVector<double>{std::vector<double>{0.25, 0.25, 0.75}});
	m_objectList.back() -> SetTransform(goldCylTfm);

	// Purple cylinder, tilted, front-right
	m_objectList.push_back(std::make_shared<qbRT::ObjCylinder> (qbRT::ObjCylinder()));
	m_objectList.back() -> m_pMaterial = purpleMat;
	qbRT::GTform purpleCylTfm;
	purpleCylTfm.SetTransform(
		qbVector<double>{std::vector<double>{-2.5, 1.5, 0.1}},
		qbVector<double>{std::vector<double>{0.0, 0.5, 0.0}},
		qbVector<double>{std::vector<double>{0.2, 0.2, 0.6}});
	m_objectList.back() -> SetTransform(purpleCylTfm);

	// === LIGHTS ===

	// Key light: bright white, upper right
	m_lightList.push_back(std::make_shared<qbRT::PointLight> (qbRT::PointLight()));
	m_lightList.back() -> m_location = qbVector<double> {std::vector<double> {5.0, -8.0, -5.0}};
	m_lightList.back() -> m_color = qbVector<double> {std::vector<double> {1.0, 1.0, 1.0}};
	m_lightList.back() -> m_intensity = 1.0;

	// Fill light: warm, upper left
	m_lightList.push_back(std::make_shared<qbRT::PointLight> (qbRT::PointLight()));
	m_lightList.back() -> m_location = qbVector<double> {std::vector<double> {-6.0, -8.0, -4.0}};
	m_lightList.back() -> m_color = qbVector<double> {std::vector<double> {1.0, 0.85, 0.65}};
	m_lightList.back() -> m_intensity = 0.5;

	// Rim light: cool blue, from above/behind
	m_lightList.push_back(std::make_shared<qbRT::PointLight> (qbRT::PointLight()));
	m_lightList.back() -> m_location = qbVector<double> {std::vector<double> {0.0, 5.0, -8.0}};
	m_lightList.back() -> m_color = qbVector<double> {std::vector<double> {0.5, 0.6, 1.0}};
	m_lightList.back() -> m_intensity = 0.4;
}


// Find the closest object hit by a ray.
bool qbRT::Scene::CastRay(const qbRT::Ray &castRay, std::shared_ptr<qbRT::ObjectBase> &closestObject,
	qbVector<double> &closestIntPoint, qbVector<double> &closestNormal, qbVector<double> &closestColor,
	qbVector<double> &closestUV)
{
	qbVector<double> intPoint(3);
	qbVector<double> localNormal(3);
	qbVector<double> localColor(3);
	double closestDist = std::numeric_limits<double>::max();
	bool hitSomething = false;

	for (auto currentObject : m_objectList)
	{
		bool validInt = currentObject -> TestIntersections(castRay, intPoint, localNormal, localColor);
		if (validInt)
		{
			double dist = (intPoint - castRay.m_point1).norm();
			if (dist < closestDist)
			{
				closestDist = dist;
				closestIntPoint = intPoint;
				closestNormal = localNormal;
				closestColor = localColor;
				closestUV = currentObject -> m_uvCoords;
				closestObject = currentObject;
				hitSomething = true;
			}
		}
	}
	return hitSomething;
}

// Recursively compute the color for a ray, handling reflection and refraction.
qbVector<double> qbRT::Scene::RenderRay(const qbRT::Ray &castRay, int remainingBounces)
{
	qbVector<double> black {std::vector<double>{0.0, 0.0, 0.0}};

	// Find closest hit.
	std::shared_ptr<qbRT::ObjectBase> closestObject = nullptr;
	qbVector<double> closestIntPoint(3);
	qbVector<double> closestNormal(3);
	qbVector<double> closestColor(3);
	qbVector<double> closestUV {std::vector<double>{0.0, 0.0}};

	if (!CastRay(castRay, closestObject, closestIntPoint, closestNormal, closestColor, closestUV))
		return black;

	// If no material, return raw object color.
	if (!closestObject -> m_pMaterial)
		return closestColor;

	auto &mat = closestObject -> m_pMaterial;

	// Compute local (Phong) color.
	qbVector<double> localColor = mat -> ComputeColor(
		m_objectList, m_lightList, closestObject,
		closestIntPoint, closestNormal, castRay, closestUV);

	// If no bounces left or no reflection/refraction, return local color.
	double reflectivity = mat -> m_reflectivity;
	double transparency = mat -> m_transparency;
	if (remainingBounces <= 0 || (reflectivity <= 0.0 && transparency <= 0.0))
		return localColor;

	// --- Reflection ---
	qbVector<double> reflColor = black;
	if (reflectivity > 0.0 || transparency > 0.0)
	{
		qbVector<double> I = castRay.m_lab;
		I.Normalize();
		double IdotN = qbVector<double>::dot(I, closestNormal);
		qbVector<double> reflDir = I - 2.0 * IdotN * closestNormal;
		qbVector<double> reflOrigin = closestIntPoint + closestNormal * 0.001;
		qbRT::Ray reflRay(reflOrigin, reflOrigin + reflDir);
		reflColor = RenderRay(reflRay, remainingBounces - 1);
	}

	// --- Refraction ---
	qbVector<double> refrColor = black;
	if (transparency > 0.0)
	{
		qbVector<double> I = castRay.m_lab;
		I.Normalize();
		double IdotN = qbVector<double>::dot(I, closestNormal);

		// Determine if we're entering or exiting the object.
		qbVector<double> N = closestNormal;
		double n1 = 1.0;  // air
		double n2 = mat -> m_ior;

		if (IdotN > 0.0)
		{
			// Exiting the object: flip normal, swap IORs.
			N = -1.0 * closestNormal;
			IdotN = -IdotN;
			std::swap(n1, n2);
		}

		double eta = n1 / n2;
		double cosI = -IdotN; // cos(theta_i), positive
		double sin2T = eta * eta * (1.0 - cosI * cosI);

		if (sin2T <= 1.0)
		{
			// Refraction is possible (no total internal reflection).
			double cosT = sqrt(1.0 - sin2T);
			qbVector<double> refrDir = eta * I + (eta * cosI - cosT) * N;
			refrDir.Normalize();

			// Offset origin in the opposite direction of the normal (going through).
			qbVector<double> refrOrigin = closestIntPoint - N * 0.001;
			qbRT::Ray refrRay(refrOrigin, refrOrigin + refrDir);
			refrColor = RenderRay(refrRay, remainingBounces - 1);
		}
		else
		{
			// Total internal reflection — all energy goes to reflection.
			refrColor = reflColor;
		}
	}

	// --- Fresnel blend (Schlick's approximation) ---
	qbVector<double> finalColor = localColor;
	if (transparency > 0.0)
	{
		qbVector<double> I = castRay.m_lab;
		I.Normalize();
		double cosI = std::abs(qbVector<double>::dot(I, closestNormal));
		double r0 = (mat->m_ior - 1.0) / (mat->m_ior + 1.0);
		r0 = r0 * r0;
		double fresnel = r0 + (1.0 - r0) * pow(1.0 - cosI, 5.0);

		// Blend: transparent objects mix refraction and reflection via Fresnel,
		// then blend with local color based on transparency.
		qbVector<double> transColor = fresnel * reflColor + (1.0 - fresnel) * refrColor;
		finalColor = (1.0 - transparency) * localColor + transparency * transColor;
	}
	else if (reflectivity > 0.0)
	{
		// Pure reflection (no transparency).
		finalColor = (1.0 - reflectivity) * localColor + reflectivity * reflColor;
	}

	return finalColor;
}

//Function to perform rendering
bool qbRT::Scene::Render(qbImage &outputImage){

	int xSize = outputImage.GetXSize();
	int ySize = outputImage.GetYSize();

	qbRT::Ray cameraRay;
	double xFact = 1.0 / (static_cast<double>(xSize) / 2.0);
	double yFact = 1.0 / (static_cast<double>(ySize) / 2.0);

	// Anti-aliasing: NxN supersampling per pixel.
	const int aaSamples = 2;
	double aaStep = 1.0 / static_cast<double>(aaSamples);
	double aaSampleCount = static_cast<double>(aaSamples * aaSamples);

	unsigned int numThreads = std::thread::hardware_concurrency();
	if (numThreads == 0) numThreads = 4;

	std::cout << "Rendering " << xSize << "x" << ySize
		<< " (" << aaSamples << "x" << aaSamples << " AA, "
		<< m_objectList.size() << " objects, "
		<< m_lightList.size() << " lights, "
		<< "max bounces: " << m_maxReflectionDepth << ", "
		<< numThreads << " threads)" << std::endl;

	auto startTime = std::chrono::high_resolution_clock::now();
	std::atomic<int> columnsCompleted(0);

	// Worker function: each thread renders a range of columns.
	auto renderWorker = [&](int xStart, int xEnd)
	{
		qbRT::Ray localRay;
		for (int x = xStart; x < xEnd; ++x)
		{
			for (int y = 0; y < ySize; ++y)
			{
				double totalR = 0.0, totalG = 0.0, totalB = 0.0;

				for (int sx = 0; sx < aaSamples; ++sx)
				{
					for (int sy = 0; sy < aaSamples; ++sy)
					{
						double offsetX = (static_cast<double>(sx) + 0.5) * aaStep - 0.5;
						double offsetY = (static_cast<double>(sy) + 0.5) * aaStep - 0.5;
						double normX = (static_cast<double>(x) + offsetX) * xFact - 1.0;
						double normY = (static_cast<double>(y) + offsetY) * yFact - 1.0;
						m_camera.GenerateRay(normX, normY, localRay);

						qbVector<double> sampleColor = RenderRay(localRay, m_maxReflectionDepth);
						totalR += sampleColor.GetElement(0);
						totalG += sampleColor.GetElement(1);
						totalB += sampleColor.GetElement(2);
					}
				}

				outputImage.SetPixel(x, y,
					std::min((totalR / aaSampleCount) * 255.0, 255.0),
					std::min((totalG / aaSampleCount) * 255.0, 255.0),
					std::min((totalB / aaSampleCount) * 255.0, 255.0));
			}
			columnsCompleted.fetch_add(1, std::memory_order_relaxed);
		}
	};

	// Launch threads, each handling a chunk of columns.
	std::vector<std::thread> threads;
	int colsPerThread = xSize / numThreads;
	int remainder = xSize % numThreads;
	int xStart = 0;
	for (unsigned int t = 0; t < numThreads; ++t)
	{
		int xEnd = xStart + colsPerThread + (t < static_cast<unsigned int>(remainder) ? 1 : 0);
		threads.emplace_back(renderWorker, xStart, xEnd);
		xStart = xEnd;
	}

	// Progress reporting from the main thread.
	int lastPercent = -1;
	while (columnsCompleted.load(std::memory_order_relaxed) < xSize)
	{
		int percent = (columnsCompleted.load(std::memory_order_relaxed) * 100) / xSize;
		if (percent % 5 == 0 && percent != lastPercent)
		{
			lastPercent = percent;
			auto now = std::chrono::high_resolution_clock::now();
			double elapsed = std::chrono::duration<double>(now - startTime).count();
			std::cout << "  " << percent << "% (" << std::fixed << std::setprecision(1) << elapsed << "s)" << std::endl;
		}
		std::this_thread::sleep_for(std::chrono::milliseconds(100));
	}

	// Wait for all threads to finish.
	for (auto &t : threads)
		t.join();

	auto endTime = std::chrono::high_resolution_clock::now();
	double totalSeconds = std::chrono::duration<double>(endTime - startTime).count();
	long long totalRays = static_cast<long long>(xSize) * ySize * aaSamples * aaSamples;
	std::cout << "Render complete: " << std::fixed << std::setprecision(2)
		<< totalSeconds << "s, "
		<< totalRays << " primary rays cast ("
		<< std::setprecision(0) << (totalRays / totalSeconds) << " rays/s)" << std::endl;

	return true;
}


