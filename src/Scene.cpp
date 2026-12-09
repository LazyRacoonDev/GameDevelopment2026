#include "Engine.h"
#include "Input.h"
#include "Textures.h"
#include "Audio.h"
#include "Render.h"
#include "Window.h"
#include "Scene.h"
#include "Log.h"
#include "Entity.h"
#include "EntityManager.h"
#include "Player.h"
#include "Map.h"
#include "Item.h"
#include "FlyingEnemy.h"
#include "WalkingEnemy.h"

Scene::Scene() : Module()
{
	name = "scene";
}

// Destructor
Scene::~Scene()
{}

// Called before render is available
bool Scene::Awake()
{
	LOG("Loading Scene");
	bool ret = true;



	return ret;
}

// Called before the first frame
bool Scene::Start()
{

	Engine::GetInstance().audio->PlayMusic("Assets/Audio/Music/level-iv-339695.wav");

	//L06 TODO 3: Call the function to load the map. 
	Engine::GetInstance().map->Load("Assets/Maps/", "MapTemplate.tmx");

	/*
	for (const auto& spawn : Engine::GetInstance().map->spawnPoints) { //recorre la lista de spawns 
		if (spawn.name == "Player") { //si el nombre de spawn es Moneda crea una
			std::shared_ptr<Player> player = std::dynamic_pointer_cast<Player>(Engine::GetInstance().entityManager->CreateEntity(EntityType::PLAYER)); //codigo reutilizado de la creacion de la moneda original
			player->position = spawn.position; // da la posiivion de spawn a la moneda
		}
		if (spawn.name == "Moneda") { //si el nombre de spawn es Moneda crea una
			std::shared_ptr<Item> item = std::dynamic_pointer_cast<Item>(Engine::GetInstance().entityManager->CreateEntity(EntityType::ITEM)); //codigo reutilizado de la creacion de la moneda original
			item->position = spawn.position; // da la posiivion de spawn a la moneda
		}
		if (spawn.name == "FlyingEnemy") { //si el nombre de spawn es FlyingEnemy crea uno
			std::shared_ptr<FlyingEnemy> flyer = std::dynamic_pointer_cast<FlyingEnemy>(Engine::GetInstance().entityManager->CreateEntity(EntityType::FLYING_ENEMY));
			flyer->position = spawn.position;
		}
		if (spawn.name == "WalkingEnemy") {
			std::shared_ptr<WalkingEnemy> walker = std::dynamic_pointer_cast<WalkingEnemy>(Engine::GetInstance().entityManager->CreateEntity(EntityType::WALKING_ENEMY));
			walker->position = spawn.position;
		}
		
	}
	*/

	for (const auto& spawn : Engine::GetInstance().map->spawnPoints) {
		CreateEntity(spawn.name, spawn.position.getX(), spawn.position.getY());
	}

	return true;
}

// Called each loop iteration
bool Scene::PreUpdate()
{
	return true;
}

// Called each loop iteration
bool Scene::Update(float dt)
{
	//L03 TODO 3: Make the camera movement independent of framerate
	float camSpeed = 1;

	if(Engine::GetInstance().input->GetKey(SDL_SCANCODE_UP) == KEY_REPEAT)
		Engine::GetInstance().render->camera.y -= (int)ceil(camSpeed * dt);

	if(Engine::GetInstance().input->GetKey(SDL_SCANCODE_DOWN) == KEY_REPEAT)
		Engine::GetInstance().render->camera.y += (int)ceil(camSpeed * dt);

	if(Engine::GetInstance().input->GetKey(SDL_SCANCODE_LEFT) == KEY_REPEAT)
		Engine::GetInstance().render->camera.x -= (int)ceil(camSpeed * dt);
	
	if(Engine::GetInstance().input.get()->GetKey(SDL_SCANCODE_RIGHT) == KEY_REPEAT)
		Engine::GetInstance().render.get()->camera.x += (int)ceil(camSpeed * dt);

	if(Engine::GetInstance().input.get()->GetKey(SDL_SCANCODE_H) == KEY_DOWN)
		helpMenu = !helpMenu;

	return true;
}

// Called each loop iteration
bool Scene::PostUpdate()
{
	bool ret = true;

	if(Engine::GetInstance().input->GetKey(SDL_SCANCODE_ESCAPE) == KEY_DOWN)
		ret = false;

	if (Engine::GetInstance().input->GetKey(SDL_SCANCODE_F5) == KEY_DOWN)
		SaveState();

	if (Engine::GetInstance().input->GetKey(SDL_SCANCODE_F6) == KEY_DOWN)
		LoadState();

	if (loadRequested) { 
		loadRequested = false; LoadState(); 
	}

	//Panel de ayuda.
	if (helpMenu) {
		SDL_Rect panel{ 20, 20, 300, 180 };
		Engine::GetInstance().render->DrawRectangle(panel, 0, 0, 0, 360, true, false);
		Engine::GetInstance().render->DrawText("Panel de ayuda y debug", 30, 30, 255, 255, 255);
		Engine::GetInstance().render->DrawText("H: Mostrar/Ocultar Panel.", 30, 45, 255, 255, 255);
		Engine::GetInstance().render->DrawText("F9: Debug Colisiones", 30, 60, 255, 255, 255);
		Engine::GetInstance().render->DrawText("F10: GodMode", 30, 75, 255, 255, 255);
		Engine::GetInstance().render->DrawText("F11: Lock 30FPS", 30, 90, 255, 255, 255);
	}
	return ret;

}

Vector2D Scene::GetPlayerPosition() {

	std::shared_ptr<Entity> playerEntity = Engine::GetInstance().entityManager->GetEntity(EntityType::PLAYER);

	if (playerEntity == nullptr) {
		return Vector2D(0, 0); //Por si player no esta inicializado
	}
	else {
		return playerEntity->position;
	}
}

std::shared_ptr<Entity> Scene::CreateEntity(const std::string& name, float x, float y) {

	EntityType type = EntityType::UNKNOWN;

	if (name == "Player")
	{
		type = EntityType::PLAYER;
	}
	else if (name == "Moneda")
	{
		type = EntityType::ITEM;
	}
	else if (name == "FlyingEnemy")
	{
		type = EntityType::FLYING_ENEMY;
	}
	else if (name == "WalkingEnemy")
	{
		type = EntityType::WALKING_ENEMY;
	}
	else if (name == "Checkpoint")
	{
		type = EntityType::CHECKPOINT;
	}
	if (type != EntityType::UNKNOWN)
	{
		std::shared_ptr<Entity> entity = Engine::GetInstance().entityManager->CreateEntity(type);
		entity->position = Vector2D(x, y);
		return entity;
	}
	else {
		LOG("Scene: unknown entity class %s", name.c_str());
		return nullptr;
	}
}

void Scene::SaveState() {
	pugi::xml_document saveFile;

	pugi::xml_node root = saveFile.append_child("savegame");

	pugi::xml_node entitiesNode = root.append_child("entities");

	for (const auto& entity : Engine::GetInstance().entityManager->entities) {

		if (!entity->active) continue;

		// The class name is what the map uses too, so the file is human readable
		std::string name = "";
		switch (entity->type) {
		case EntityType::PLAYER:
				name = "Player";
				break;
		case EntityType::ITEM:
			name = "Moneda";
			break;
		case EntityType::FLYING_ENEMY:
			name = "FlyingEnemy";
			break;
		case EntityType::WALKING_ENEMY:
			name = "WalkingEnemy";
			break;
		case EntityType::CHECKPOINT:
			name = "Checkpoint";
			break;
		default: break;
		}

		if (name.empty()) continue;

		pugi::xml_node entityNode = entitiesNode.append_child("entity");
		
		entityNode.append_attribute("name") = name.c_str();
		entityNode.append_attribute("x") = entity->position.getX();
		entityNode.append_attribute("y") = entity->position.getY();

	}

	if (saveFile.save_file("savegame.xml")) {
		LOG("Game saved to savegame.xml");
	}
	else {
		LOG("Could not write savegame.xml");
	}
}

void Scene::LoadState() {
	pugi::xml_document saveFile;
	pugi::xml_parse_result result = saveFile.load_file("savegame.xml");

	if (!result)
	{
		LOG("No saved gamte to load (savegame.xml: %s)", result.description());
		return;
	}
	Engine::GetInstance().entityManager->DestroyAll();

	pugi::xml_node root = saveFile.child("savegame");
	for (pugi::xml_node entityNode = root.child("entities").child("entity"); entityNode; entityNode = entityNode.next_sibling("entity"))
	{
		CreateEntity(entityNode.attribute("name").as_string(), entityNode.attribute("x").as_float(), entityNode.attribute("y").as_float());
	}
}

void Scene::RequestLoad() {
	loadRequested = true;
}

// Called before quitting
bool Scene::CleanUp()
{
	LOG("Freeing scene");

	return true;
}
