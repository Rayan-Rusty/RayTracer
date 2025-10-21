//External includes
#include "SDL.h"
#include "SDL_surface.h"

//Project includes
#include "Renderer.h"
#include "Math.h"
#include "Matrix.h"
#include "Material.h"
#include "Scene.h"
#include "Utils.h"


using namespace dae;

Renderer::Renderer(SDL_Window * pWindow) :
	m_pWindow(pWindow),
	m_pBuffer(SDL_GetWindowSurface(pWindow))
{
	//Initialize
	SDL_GetWindowSize(pWindow, &m_Width, &m_Height);
	m_pBufferPixels = static_cast<uint32_t*>(m_pBuffer->pixels);
}

void Renderer::Render(Scene* pScene) const
{
	Camera& camera = pScene->GetCamera();
	auto& materials = pScene->GetMaterials();
	auto& lights = pScene->GetLights();

	camera.cameraToWorld = camera.CalculateCameraToWorld();


	for (int px{}; px < m_Width; ++px)
	{
		for (int py{}; py < m_Height; ++py)
		{



			float aspectRatio{ static_cast<float>(m_Width) / m_Height };
			float xNdc{2 * ((px + 0.5f )/ static_cast<float>(m_Width)) - 1};
			float yNdc{ 1 - 2 * ((py + 0.5f) / static_cast<float>(m_Height)) };

			float fovScale = tanf((camera.fovAngle * PI / 180.f) /2);;// tan(angle in radians/ 2)


			Vector3 rayDirection{(xNdc * aspectRatio )* fovScale  , yNdc * fovScale, 1.0f};
			rayDirection.Normalize();

			rayDirection = camera.cameraToWorld.TransformVector(rayDirection);
			rayDirection.Normalize();


			Ray viewRay{ camera.origin , rayDirection };


			ColorRGB finalColor{};

			HitRecord closestHit{};

			pScene->GetClosestHit(viewRay, closestHit);

			if (closestHit.didHit)
			{
				//finalColor = materials[closestHit.materialIndex]->Shade();

				
				for (const Light& light : lights)
				{
					//seperate point :D
					Vector3 hitOrigin{ closestHit.origin + Vector3{closestHit.normal* 0.001f } };

					//hitorigin  from the point to each light
					Vector3 toLight = LightUtils::GetDirectionToLight(light, hitOrigin);

					float distanceToLight = toLight.Normalize();

					Ray lightRay{ hitOrigin , toLight };


					lightRay.max = distanceToLight;
					lightRay.min = 0.0001f;
					bool inShadow = pScene->DoesHit(lightRay);
					Vector3 viewDirFromSurface = (camera.origin - hitOrigin).Normalized();
					float observedArea = Vector3::Dot(closestHit.normal, lightRay.direction);
					if (!inShadow && observedArea > 0)
					{

						ColorRGB radiance = LightUtils::GetRadiance(light, hitOrigin);
						finalColor += radiance * materials[closestHit.materialIndex]->Shade(closestHit, lightRay.direction.Normalized(), viewRay.direction.Normalized()) * observedArea;

					}
					
				}


			}


			//Update Color in Buffer
			finalColor.MaxToOne();

			m_pBufferPixels[px + (py * m_Width)] = SDL_MapRGB(m_pBuffer->format,
				static_cast<uint8_t>(finalColor.r * 255),
				static_cast<uint8_t>(finalColor.g * 255),
				static_cast<uint8_t>(finalColor.b * 255));
		}
	}

	//@END
	//Update SDL Surface
	SDL_UpdateWindowSurface(m_pWindow);
}

bool Renderer::SaveBufferToImage() const
{
	return SDL_SaveBMP(m_pBuffer, "RayTracing_Buffer.bmp");
}

void Renderer::TaskOne(int px, int py) const // Gradient
{
	float aspectRatio{ static_cast<float>(m_Width) / m_Height };
	float xNdc{ 2 * ((px + 0.5f) / static_cast<float>(m_Width)) - 1 };
	float yNdc{ 1 - 2 * ((py + 0.5f) / static_cast<float>(m_Height)) };

	Vector3 rayDirection{ xNdc , yNdc , 1.0f };
	rayDirection.Normalized();

	Ray hitRay{ {0,0,0} , rayDirection };


	ColorRGB finalColor{ rayDirection.x, rayDirection.y, rayDirection.z };

}

void Renderer::TaskTwo(int px, int py , Scene* pScene) const
{
	Camera& camera = pScene->GetCamera();
	auto& materials = pScene->GetMaterials();
	auto& lights = pScene->GetLights();

	float gradient = px / static_cast<float>(m_Width);
	gradient += py / static_cast<float>(m_Height);


	float aspectRatio{ static_cast<float>(m_Width) / m_Height };
	float xNdc{ 2 * ((px + 0.5f) / static_cast<float>(m_Width)) - 1 };
	float yNdc{ 1 - 2 * ((py + 0.5f) / static_cast<float>(m_Height)) };

	Vector3 rayDirection{ xNdc * aspectRatio  , yNdc , 1.0f };
	rayDirection.Normalize();

	Ray viewRay{ {0,0,0} , rayDirection };


	ColorRGB finalColor{};

	HitRecord closestHit{};

	Sphere testSphere{ {0,0,100.f} ,50.f ,0 };

	GeometryUtils::HitTest_Sphere(testSphere, viewRay, closestHit);

	if (closestHit.didHit)
	{
		finalColor = materials[closestHit.materialIndex]->Shade();
	}


	//Update Color in Buffer
	finalColor.MaxToOne();

	m_pBufferPixels[px + (py * m_Width)] = SDL_MapRGB(m_pBuffer->format,
		static_cast<uint8_t>(finalColor.r * 255),
		static_cast<uint8_t>(finalColor.g * 255),
		static_cast<uint8_t>(finalColor.b * 255));
}

void Renderer::TaskThree(int px, int py, Scene* pScene) const
{
	Camera& camera = pScene->GetCamera();
	auto& materials = pScene->GetMaterials();
	auto& lights = pScene->GetLights();

	float gradient = px / static_cast<float>(m_Width);
	gradient += py / static_cast<float>(m_Height);


	float aspectRatio{ static_cast<float>(m_Width) / m_Height };
	float xNdc{ 2 * ((px + 0.5f) / static_cast<float>(m_Width)) - 1 };
	float yNdc{ 1 - 2 * ((py + 0.5f) / static_cast<float>(m_Height)) };

	Vector3 rayDirection{ xNdc * aspectRatio  , yNdc , 1.0f };
	rayDirection.Normalize();

	Ray viewRay{ {0,0,0} , rayDirection };


	ColorRGB finalColor{};

	HitRecord closestHit{};

	Sphere testSphere{ {0,0,100.f} ,50.f ,0 };

	GeometryUtils::HitTest_Sphere(testSphere, viewRay, closestHit);

	if (closestHit.didHit)
	{
		closestHit.materialIndex = 2;
		finalColor = materials[closestHit.materialIndex]->Shade();
		const float scaled_t = (closestHit.t - 50.f) / 40.f;
		finalColor = { scaled_t , scaled_t , scaled_t };
	}


	//Update Color in Buffer
	finalColor.MaxToOne();

	m_pBufferPixels[px + (py * m_Width)] = SDL_MapRGB(m_pBuffer->format,
		static_cast<uint8_t>(finalColor.r * 255),
		static_cast<uint8_t>(finalColor.g * 255),
		static_cast<uint8_t>(finalColor.b * 255));
}