#pragma once

#include "Entity.h"
#include "Animation.h"
#include "Pathfinding.h"
#include <SDL3/SDL.h>

struct SDL_Texture;

class FlyingEnemy : public Entity
{
public:

	FlyingEnemy();
	virtual ~FlyingEnemy();

	bool Awake();

	bool Start();

	bool Update(float dt);

	bool CleanUp();

	bool Destroy();

	void OnCollision(PhysBody* physA, PhysBody* physB);

private:

	SDL_Texture* texture;
	int texW, texH;

	AnimationSet anims;

	float speed = 2.0f; 

	PhysBody* pbody;

	std::shared_ptr<Pathfinding> pathfinding; //puntero compartido para pathfinding
	Vector2D lastPlayerTile =Vector2D(-1,-1); //variable para ultima posicion de jugador

	Vector2D lastMyTile = Vector2D(-1, -1); //variable para la ultima posicion del enemigo

	void ComputePathToPlayer(); //funcion para calcular camino

	void FollowPath(); //funcion para seguir el camino
};

