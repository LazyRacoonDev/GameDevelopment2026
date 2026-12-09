#include "EntityManager.h"
#include "Player.h"
#include "Engine.h"
#include "Textures.h"
#include "Scene.h"
#include "Log.h"
#include "Item.h"
#include "FlyingEnemy.h"
#include "WalkingEnemy.h"
#include "Checkpoint.h"

EntityManager::EntityManager() : Module()
{
	name = "entitymanager";
}

// Destructor
EntityManager::~EntityManager()
{}

// Called before render is available
bool EntityManager::Awake()
{
	LOG("Loading Entity Manager");
	return true;
}

bool EntityManager::Start() {
	InitialisePending();

	return true;
}

// Called before quitting
bool EntityManager::CleanUp()
{
	bool ret = true;

	for(const auto entity : entities)
	{
		if (entity->active == false) continue;
		ret = entity->CleanUp();
	}

	entities.clear();
	pending.clear();
	return ret;
}

std::shared_ptr<Entity> EntityManager::CreateEntity(EntityType type)
{
	std::shared_ptr<Entity> entity = std::make_shared<Entity>();

	switch (type)
	{
	case EntityType::PLAYER:
		entity = std::make_shared<Player>();
		break;
	case EntityType::ITEM:
		entity = std::make_shared<Item>();
		break;
	case EntityType::FLYING_ENEMY:
		entity = std::make_shared<FlyingEnemy>();
		break;
	case EntityType::WALKING_ENEMY:
		entity = std::make_shared<WalkingEnemy>();
		break;
	case EntityType::CHECKPOINT:
		entity = std::make_shared<Checkpoint>();
		break;
	default:
		break;
	}

	pending.push_back(entity); 

	return entity;
}

void EntityManager::DestroyEntity(std::shared_ptr<Entity> entity)
{
	entity->CleanUp();
	entities.remove(entity);
}

void EntityManager::AddEntity(std::shared_ptr<Entity> entity)
{
	if ( entity != nullptr) pending.push_back(entity);
}

bool EntityManager::Update(float dt)
{
	InitialisePending();
	bool ret = true;
	for(const auto entity : entities)
	{
		if (entity->active == false) continue;
		ret = entity->Update(dt);
	}
	return ret;
}

//Busca la entidad de un tipo
std::shared_ptr<Entity> EntityManager::GetEntity(EntityType type)
{
	for (const auto& entity : entities)
	{
		if (entity->type == type) return entity;
	}

	return nullptr;
}

//Arranca las entidades creadas despues del inicio
void EntityManager::InitialisePending() {
	if (pending.empty()) return;

	std::list<std::shared_ptr<Entity>>batch;
	batch.swap(pending);

	for (const auto& entity : batch) entity->Awake();
	for (const auto& entity : batch) entity->Start();

	entities.splice(entities.end(), batch);
}

//Se encarga de limpiar todas las entidades
void EntityManager::DestroyAll() {
	for (const auto& entity : entities) entity->CleanUp();
	for (const auto& entity : pending) entity->CleanUp();

	entities.clear();
	pending.clear();
}