#pragma once
#include <fstream>
#include "Math.h"
#include "DataTypes.h"

namespace dae
{
	namespace GeometryUtils
	{
#pragma region Sphere HitTest
		//SPHERE HIT-TESTS
		inline bool HitTest_Sphere(const Sphere& sphere, const Ray& ray, HitRecord& hitRecord, bool ignoreHitRecord = false)
		{
			//todo W1
			//throw std::runtime_error("Not Implemented Yet");
			//return false;



			//L = oSphere - Oray

			Vector3 L = sphere.origin - ray.origin;

			//tca = L * d
			float tca = Vector3::Dot(L, ray.direction);
			
			//od2 = ||reject(L,d)||2

			float od = sqrtf(Vector3::Dot(L,L) - (tca * tca));

			//thc = sqrt(r2 - od2)
			float thc = sqrtf((sphere.radius * sphere.radius) - (od * od));
			


			float A = Vector3::Dot(ray.direction, ray.direction);
			float B = Vector3::Dot((2*ray.direction),(ray.origin - sphere.origin));
			float C = Vector3::Dot((ray.origin - sphere.origin), (ray.origin - sphere.origin)) - (sphere.radius * sphere.radius);

			float discriminant = (B * B) - 4 * A * C;
			if (discriminant < 0) return false; // No intersection || finding discriminant

			float sqrtDiscriminant = sqrtf(discriminant);
			float t0 = (-B - sqrtDiscriminant )/( 2 * A);
			float t1 = (-B + sqrtDiscriminant )/ (2 * A);


			float t = (t0 > ray.min && t0 < ray.max ) ? t0 : t1; // choosing between two itnersection points || do it differently
			if (t < ray.min || t > ray.max) return false; // is it valid

			Vector3 P = (ray.origin + (t * ray.direction)); //this is the hitpoint (P = Oray + td)


			if (!ignoreHitRecord)
			{

				hitRecord.origin = P;
				hitRecord.normal = (P - sphere.origin).Normalized();
				hitRecord.t = t;
				hitRecord.didHit = true;
				hitRecord.materialIndex = sphere.materialIndex; 
			}

			return true;
		}

		inline bool HitTest_Sphere(const Sphere& sphere, const Ray& ray)
		{
			HitRecord temp{};
			return HitTest_Sphere(sphere, ray, temp, true);
		}
#pragma endregion
#pragma region Plane HitTest
		//PLANE HIT-TESTS
		inline bool HitTest_Plane(const Plane& plane, const Ray& ray, HitRecord& hitRecord, bool ignoreHitRecord = false)
		{
			//todo W1
			// t = ( oPlane * oRay )* n / d * n
			
			float t = Vector3::Dot((plane.origin - ray.origin) , plane.normal ) / Vector3::Dot(ray.direction , plane.normal);
			Vector3 P = ray.origin + t * ray.direction;

			//if (t < ray.min && t > ray.max) return false;

			if (t > ray.max || t < ray.min)
			{
				hitRecord.didHit = false;
				return false;
			}

			if (!ignoreHitRecord)
			{
				hitRecord.didHit = true;
				hitRecord.normal = plane.normal;
				hitRecord.origin = P;
				hitRecord.t = t;
				hitRecord.materialIndex = plane.materialIndex;
			}

			return true;
		}

		inline bool HitTest_Plane(const Plane& plane, const Ray& ray)
		{
			HitRecord temp{};
			return HitTest_Plane(plane, ray, temp, true);
		}
#pragma endregion
#pragma region Triangle HitTest
		//TRIANGLE HIT-TESTS
		inline bool HitTest_Triangle(const Triangle& triangle, const Ray& ray, HitRecord& hitRecord, bool ignoreHitRecord = false)
		{
			//todo W5

			Vector3 a = triangle.v1 - triangle.v0;
			Vector3 b = triangle.v2 - triangle.v0;

			Vector3 n = Vector3::Cross(a, b);

			if (AreEqual(Vector3::Dot(n, ray.direction), 0)) return false;

			Vector3 L { triangle.v0 - ray.origin};
			
			float t = Vector3::Dot(L, n) / Vector3::Dot(ray.direction, n);

			const float dot = Vector3::Dot(triangle.normal, ray.direction);

			switch (triangle.cullMode)
			{
			case TriangleCullMode::BackFaceCulling:
				if (dot > 0) return false;
				break;

			case TriangleCullMode::FrontFaceCulling:
				if (dot < 0) return false;
				break;
			case TriangleCullMode::NoCulling:
				break;
			}

			if (t > ray.max || t < ray.min ) return false;
			
			Vector3 P = ray.origin + ray.direction * t;

			
			Vector3 e1 = triangle.v1 - triangle.v0;
			Vector3 e2 = triangle.v2 - triangle.v1;
			Vector3 e3 = triangle.v0- triangle.v2;

			Vector3 pVector1 = P - triangle.v1;
			Vector3 pVector2 = P - triangle.v2;
			Vector3 pVector3 = P - triangle.v0;
			if (Vector3::Dot(Vector3::Cross(e1, pVector1) , triangle.normal) <0) return false;
			if (Vector3::Dot(Vector3::Cross(e2, pVector2) , triangle.normal) <0) return false;
			if (Vector3::Dot(Vector3::Cross(e3, pVector3) , triangle.normal) <0) return false;



			if (!ignoreHitRecord)
			{
				hitRecord.didHit = true;
				hitRecord.normal = triangle.normal;
				hitRecord.origin = P;
				hitRecord.t = t;
				hitRecord.materialIndex = triangle.materialIndex;
			}

			return true;
		}

		inline bool HitTest_Triangle(const Triangle& triangle, const Ray& ray)
		{
			HitRecord temp{};
			return HitTest_Triangle(triangle, ray, temp, true);
		}
#pragma endregion
#pragma region TriangeMesh HitTest
		inline bool HitTest_TriangleMesh(const TriangleMesh& mesh, const Ray& ray, HitRecord& hitRecord, bool ignoreHitRecord = false)
		{
			bool didHit = false;
			HitRecord tempHit{};
			hitRecord.t = FLT_MAX;

			for (size_t i = 0; i < mesh.indices.size(); i += 3)
			{
				const Vector3 v0 = mesh.transformedPositions[mesh.indices[i]];
				const Vector3 v1 = mesh.transformedPositions[mesh.indices[i + 1]];
				const Vector3 v2 = mesh.transformedPositions[mesh.indices[i + 2]];

				Triangle tempTriangle{ v0, v1, v2 };
				tempTriangle.cullMode = mesh.cullMode; 
				tempTriangle.materialIndex = mesh.materialIndex;
				tempTriangle.normal = mesh.transformedNormals[i / 3];

				if (GeometryUtils::HitTest_Triangle(tempTriangle, ray, tempHit))
				{
					if (tempHit.t < hitRecord.t)
					{
						hitRecord = tempHit;
						hitRecord.didHit = true;
						didHit = true;
					}
				}
			}

			return didHit;
		}

		inline bool HitTest_TriangleMesh(const TriangleMesh& mesh, const Ray& ray)
		{
			HitRecord temp{};
			return HitTest_TriangleMesh(mesh, ray, temp, true);
		}
#pragma endregion
	}

	namespace LightUtils
	{
		//Direction from target to light
		inline Vector3 GetDirectionToLight(const Light& light, const Vector3 origin)
		{
			//todo W3
			if (light.type == LightType::Point)
			{
				return (light.origin - origin);
			}
			else if(light.type == LightType::Directional)
			{
				return -light.direction;
			}
			return { };
		}

		inline ColorRGB GetRadiance(const Light& light, const Vector3& target)
		{
			//todo W3
			
			float phi = 4 * PI * light.intensity;

			float irradiance = light.intensity / Vector3::Dot(light.origin -target , light.origin - target);
			

			return {light.color * irradiance};
		}
	}

	namespace Utils
	{
		//Just parses vertices and indices
#pragma warning(push)
#pragma warning(disable : 4505) //Warning unreferenced local function
		static bool ParseOBJ(const std::string& filename, std::vector<Vector3>& positions, std::vector<Vector3>& normals, std::vector<int>& indices)
		{
			std::ifstream file(filename);
			if (!file)
				return false;

			std::string sCommand;
			// start a while iteration ending when the end of file is reached (ios::eof)
			while (!file.eof())
			{
				//read the first word of the string, use the >> operator (istream::operator>>) 
				file >> sCommand;
				//use conditional statements to process the different commands	
				if (sCommand == "#")
				{
					// Ignore Comment
				}
				else if (sCommand == "v")
				{
					//Vertex
					float x, y, z;
					file >> x >> y >> z;
					positions.push_back({ x, y, z });
				}
				else if (sCommand == "f")
				{
					float i0, i1, i2;
					file >> i0 >> i1 >> i2;

					indices.push_back((int)i0 - 1);
					indices.push_back((int)i1 - 1);
					indices.push_back((int)i2 - 1);
				}
				//read till end of line and ignore all remaining chars
				file.ignore(1000, '\n');

				if (file.eof())
					break;
			}

			//Precompute normals
			for (uint64_t index = 0; index < indices.size(); index += 3)
			{
				uint32_t i0 = indices[index];
				uint32_t i1 = indices[index + 1];
				uint32_t i2 = indices[index + 2];

				Vector3 edgeV0V1 = positions[i1] - positions[i0];
				Vector3 edgeV0V2 = positions[i2] - positions[i0];
				Vector3 normal = Vector3::Cross(edgeV0V1, edgeV0V2);

				if (std::isnan(normal.x))
				{
					int k = 0;
				}

				normal.Normalize();
				if (std::isnan(normal.x))
				{
					int k = 0;
				}

				normals.push_back(normal);
			}

			return true;
		}
#pragma warning(pop)
	}
}