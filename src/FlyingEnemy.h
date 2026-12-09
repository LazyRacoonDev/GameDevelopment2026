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

	void Kill();

private:

	SDL_Texture* texture;
	int texW, texH;

	AnimationSet anims;

	float speed = 2.0f; 

	PhysBody* pbody;

	std::shared_ptr<Pathfinding> pathfinding; //puntero compartido para pathfinding
	Vector2D lastPlayerTile =Vector2D(-1,-1); //variable para la posicion objetivo
	Vector2D lastMyTile = Vector2D(-1, -1); //variable para la ultima posicion del enemigo
	Vector2D targetTile; //la casilla que busca la avispa

	void ComputePathToPlayer(Vector2D targetTile); //funcion para calcular camino hasta targetTile

	void FollowPath(); //funcion para seguir el camino

	bool dead = false;
};

