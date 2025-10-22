#pragma once
#include <SDL_keyboard.h>
#include <SDL_mouse.h>
#include "Math.h"
#include "Timer.h"

namespace dae
{
	struct Camera final
	{
		Camera() = default;
		Camera(const Vector3& _origin, float _fovAngle) :
			origin{ _origin },
			fovAngle{ _fovAngle }
		{}

		Vector3 origin{};
		float fovAngle{ 90.f };

		//Vector3 forward{ 0.266f , -0.453f , 0.860f};
		Vector3 forward{ Vector3::UnitZ };
		Vector3 up{ Vector3::UnitY };
		Vector3 right{ Vector3::UnitX };

		float totalPitch{ 0.f };
		float totalYaw{ 0.f };

		Matrix cameraToWorld{};

		Matrix CalculateCameraToWorld()
		{
			//todo: W2


			Vector3 forwardNormal = forward.Normalized();
			//right = normalize(WorldUp X Forward)
			Vector3 RightNormal = Vector3::Cross({ 0 , 1 ,0 }, forwardNormal).Normalized();
			//Up = normalize(Forward X Right)
			Vector3 UpNormal = Vector3::Cross(forwardNormal, RightNormal).Normalized();

			Matrix camToWorld{
				RightNormal,
				UpNormal,
				forwardNormal,
				origin
			};


			return camToWorld;
		}

		void Update(Timer* pTimer)
		{
			const float deltaTime = pTimer->GetElapsed();

			//Keyboard Input
			const uint8_t* pKeyboardState = SDL_GetKeyboardState(nullptr);
			Vector3 moveDirection{ 0,0,0 };



			if (pKeyboardState[SDL_SCANCODE_W])
			{
				moveDirection += forward;
			}
			else if (pKeyboardState[SDL_SCANCODE_S])
			{
				moveDirection -= forward;
			}
			else if (pKeyboardState[SDL_SCANCODE_A])
			{
				moveDirection -= right;
			}
			else if (pKeyboardState[SDL_SCANCODE_D])
			{
				moveDirection += right;
			}

			if (moveDirection.SqrMagnitude() > 0 )
			{
				moveDirection.Normalize();
				origin += moveDirection * deltaTime;
			}

			//Mouse Input
			int mouseX{}, mouseY{};
			const uint32_t mouseState = SDL_GetRelativeMouseState(&mouseX, &mouseY);



			const float rotationSpeed{ 0.01f };
			if ((mouseState & SDL_BUTTON_LMASK) == SDL_BUTTON_LMASK)
			{
				totalYaw -= mouseX * rotationSpeed * deltaTime;
			}

			if ((mouseState & SDL_BUTTON_RMASK) == SDL_BUTTON_RMASK)
			{
				totalPitch -= mouseY * rotationSpeed * deltaTime;
			}

			const float cosPitch{ cos(totalPitch) };
			const float sinPitch{ sin(totalPitch) };
			const float cosYaw{ cos(totalYaw) };
			const float sinYaw{ sin(totalYaw) };

			const Matrix xRotation{ Vector4{1, 0, 0, 0}, Vector4{0, cosPitch, sinPitch, 0}, Vector4{0, -sinPitch, cosPitch, 0},  Vector4{0, 0, 0, 1} };
			const Matrix yRotation{ Vector4{cosYaw, 0, -sinYaw, 0}, Vector4{0, 1, 0, 0}, Vector4{sinYaw, 0, cosYaw, 0},  Vector4{0, 0, 0, 1} };

			const Matrix finalRotation{ xRotation * yRotation };

			forward = finalRotation.TransformVector(Vector3::UnitZ);
			forward.Normalize();

		
		}
	};
}
