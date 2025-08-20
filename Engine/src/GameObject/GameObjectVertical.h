#ifndef GAME_OBJECT_VERTICAL_H
#define GAME_OBJECT_VERTICAL_H

#include "GameObject.h"

namespace Azul
{

	class GameObjectVertical : public GameObject
	{
	public:
		GameObjectVertical() = delete;
		GameObjectVertical(const GameObjectVertical&) = delete;
		GameObjectVertical& operator = (const GameObjectVertical&) = delete;
		virtual ~GameObjectVertical();

		GameObjectVertical(GraphicsObject* poGraphicsObject);

		void Update() override;

	private:
		float delta_y;
	};

}
#endif


