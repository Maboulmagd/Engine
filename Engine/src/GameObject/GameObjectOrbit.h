#ifndef GAME_OBJECT_ORBIT_H
#define GAME_OBJECT_ORBIT_H

#include "GameObject.h"

namespace Azul
{

	class GameObjectOrbit : public GameObject
	{
	public:
		GameObjectOrbit() = delete;
		GameObjectOrbit(const GameObjectOrbit&) = delete;
		GameObjectOrbit& operator = (const GameObjectOrbit&) = delete;
		virtual ~GameObjectOrbit();

		GameObjectOrbit(GraphicsObject* poGraphicsObject);

		void Update() override;

		void SetOrbitOffset(const float _xOrbitOffset, const float _yOrbitOffset, const float _zOrbitOffset) override;

	private:
		float xOrbitOffset;
		float yOrbitOffset;
		float zOrbitOffset;
	};

}
#endif


