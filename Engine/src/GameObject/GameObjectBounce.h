#ifndef GAME_OBJECT_BOUNCE_H
#define GAME_OBJECT_BOUNCE_H

#include "GameObject.h"

namespace Azul
{

	class GameObjectBounce : public GameObject
	{
	public:
		GameObjectBounce() = delete;
		GameObjectBounce(const GameObjectBounce&) = delete;
		GameObjectBounce& operator = (const GameObjectBounce&) = delete;
		virtual ~GameObjectBounce();

		GameObjectBounce(GraphicsObject* poGraphicsObject);

		void Update() override;

	private:
		float delta_x;
		float delta_y;
	};

}
#endif


