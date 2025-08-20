#ifndef GAME_OBJECT_HORIZONTAL_H
#define GAME_OBJECT_HORIZONTAL_H

#include "GameObject.h"

namespace Azul
{

	class GameObjectHorizontal : public GameObject
	{
	public:
		GameObjectHorizontal() = delete;
		GameObjectHorizontal(const GameObjectHorizontal&) = delete;
		GameObjectHorizontal& operator = (const GameObjectHorizontal&) = delete;
		virtual ~GameObjectHorizontal();

		GameObjectHorizontal(GraphicsObject* poGraphicsObject);

		void Update() override;

	private:
		float delta_x;
	};

}
#endif


