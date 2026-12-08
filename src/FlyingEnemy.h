#pragma once

#include "Entity.h"
#include "Animation.h"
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

public:


private:

	SDL_Texture* texture;
	int texW, texH;

	AnimationSet anims;

	float speed = 2.0f; 

	PhysBody* pbody;
};

