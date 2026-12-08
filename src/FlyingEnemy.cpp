#include "Engine.h"
#include "Textures.h"
#include "Audio.h"
#include "Input.h"
#include "Render.h"
#include "Scene.h"
#include "Log.h"
#include "Physics.h"
#include "EntityManager.h"
#include "FlyingEnemy.h"

FlyingEnemy::FlyingEnemy() : Entity(EntityType::FLYING_ENEMY)
{
	name = "flyingEnemy";
}

FlyingEnemy::~FlyingEnemy() {}

bool FlyingEnemy::Awake() {
	return true;
}

bool FlyingEnemy::Start() {

	//initilize textures
	texture = Engine::GetInstance().textures->Load("Assets/Textures/enemies/flying/flyingenemy_move.png");
	texW = 32;
	texH = 32;
	
	// L08 TODO 4: Add a physics to an item - initialize the physics body
	pbody = Engine::GetInstance().physics->CreateCircle((int)position.getX() + texH / 2, (int)position.getY() + texH / 2, texH / 2, bodyType::DYNAMIC);

	// L08 TODO 7: Assign collider type
	pbody->ctype = ColliderType::ENEMY;
	pbody->listener = this;

	Engine::GetInstance().physics->SetGravityScale(pbody, 0.0f); 

	return true;
}

bool FlyingEnemy::Update(float dt)
{
	if (!active) return true;

	// L08 TODO 4: Add a physics to an item - update the position of the object from the physics.  
	int x, y;
	pbody->GetPosition(x, y);
	position.setX((float)x);
	position.setY((float)y);

	SDL_Rect frame{ 0,0,32,32 };
	Engine::GetInstance().render->DrawTexture(texture, x -texW / 2, y - texH / 2, &frame);

	return true;
}

bool FlyingEnemy::CleanUp()
{
	Engine::GetInstance().textures->UnLoad(texture);
	Engine::GetInstance().physics->DeletePhysBody(pbody);
	return true;
}

bool FlyingEnemy::Destroy()
{
	LOG("Destroying flying enemy");
	active = false;
	Engine::GetInstance().entityManager->DestroyEntity(shared_from_this());
	return true;
}

void FlyingEnemy::OnCollision(PhysBody* physA, PhysBody* physB) {
}