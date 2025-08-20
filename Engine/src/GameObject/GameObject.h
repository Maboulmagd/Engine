//----------------------------------------------------------------------------
// Copyright 2024, Ed Keenan, all rights reserved.
//----------------------------------------------------------------------------

#ifndef GAME_OBJECT_H
#define GAME_OBJECT_H

#include "MathEngine.h"
#include "Mesh.h"
#include "ShaderObject.h"
#include "GraphicsObject.h"
#include "PCSNode.h"

namespace Azul
{

	class GameObject : public PCSNode
	{
	public:
		GameObject() = delete;
		GameObject(const GameObject &) = delete;
		GameObject &operator = (const GameObject &) = delete;
		virtual ~GameObject();

		GameObject(GraphicsObject *poGraphicsObject);

		virtual void Update();
		void Draw();

		Mat4 *GetWorld();
		void SetWorld(Mat4 *world);

		float GetRotationAngleDelta() const;
		void setRotationAngleDelta(const float delta_angle);

		void SetScale(const float _sx, const float _sy, const float _sz);
		void SetRotate(const float _xAngle, const float _yAngle, const float _zAngle);
		void SetTranslate(const float _x, const float _y, const float _z);

		virtual void SetOrbitOffset(const float _xOrbitOffset, const float _yOrbitOffset, const float _zOrbitOffset);

	protected:
		float delta_angle;

		float sx;
		float sy;
		float sz;
		float xAngle;
		float yAngle;
		float zAngle;
		float x;
		float y;
		float z;

		Mat4 *poWorld;
		GraphicsObject *poGraphicsObject;
	};

}
#endif


// --- End of File ---
