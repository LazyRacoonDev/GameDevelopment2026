#include "Checkpoint.h"
#include "Engine.h"
#include "Textures.h"
#include "Audio.h"
#include "Input.h"
#include "Render.h"
#include "Scene.h"
#include "Log.h"
#include "Physics.h"
#include "EntityManager.h"

Checkpoint::Checkpoint() : Entity(EntityType::CHECKPOINT)
{
	name = "checkpoint";
}

Checkpoint::~Checkpoint() {}

bool Checkpoint::Awake() {
	return true;
}

bool Checkpoint::Start() {

	// L08 TODO 4: Add a physics to an Checkpoint - initialize the physics body

	pbody = Engine::GetInstance().physics->CreateRectangleSensor((int)position.getX(), (int)position.getY(),32, 64, bodyType::STATIC);

	// L08 TODO 7: Assign collider type
	pbody->ctype = ColliderType::CHECKPOINT;

	// Set this class as the listener of the pbody
	pbody->listener = this;   // so Begin/EndContact can call back to Checkpoint

	return true;
}

bool Checkpoint::Update(float dt)
{
	if (!active) return true;

	SDL_Rect rect{ (int)position.getX() - 16, (int)position.getY() - 32, 32, 64 };
	if (activated) {
		Engine::GetInstance().render->DrawRectangle(rect, 0, 200, 0, 180, true, true);
	}
	else {
		Engine::GetInstance().render->DrawRectangle(rect, 128, 128, 128, 180, true, true);
	}

	return true;
}

bool Checkpoint::CleanUp()
{
	Engine::GetInstance().physics->DeletePhysBody(pbody);
	return true;
}

bool Checkpoint::Destroy()
{
	LOG("Destroying Checkpoint");
	active = false;
	Engine::GetInstance().entityManager->DestroyEntity(shared_from_this());
	return true;
}