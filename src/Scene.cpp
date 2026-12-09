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

	Engine::GetInstance().map->Load("Assets/Maps/", "MapTemplate.tmx");

	//Crea cada entidad del mapa segun nombre y posición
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
		Engine::GetInstance().render->DrawRectangle(panel, 0, 0, 0, 180, true, false);
		Engine::GetInstance().render->DrawText("Panel de ayuda y debug", 30, 30, 255, 255, 255);
		Engine::GetInstance().render->DrawText("H: Mostrar/Ocultar Panel.", 30, 45, 255, 255, 255);
		Engine::GetInstance().render->DrawText("F5: Guardar estado de juego", 30, 60, 255, 255, 255);
		Engine::GetInstance().render->DrawText("F6: Cargar estado de  juego guardado", 30, 75, 255, 255, 255);
		Engine::GetInstance().render->DrawText("F9: Mostrar colisiones y pathfinding", 30, 90, 255, 255, 255);
		Engine::GetInstance().render->DrawText("F10: God Mode", 30, 105, 255, 255, 255);
		Engine::GetInstance().render->DrawText("F11: Lockear a 30FPS", 30, 120, 255, 255, 255);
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

//Crea una entidad segun su nombre y la coloca en X o Y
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

// Guarda en savegame.xml el tipo y la posición de cada entidad
void Scene::SaveState() {
	pugi::xml_document saveFile;

	pugi::xml_node root = saveFile.append_child("savegame");

	pugi::xml_node entitiesNode = root.append_child("entities");

	for (const auto& entity : Engine::GetInstance().entityManager->entities) {

		if (!entity->active) continue;

		// Se traduce el tipo al nombre que usa el mapa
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

//Destruye todo y carga el ultimo SaveState 
void Scene::LoadState() {
	pugi::xml_document saveFile;
	pugi::xml_parse_result result = saveFile.load_file("savegame.xml");

	//Si no hay partida guardada no destruye nada
	if (!result)
	{
		LOG("No saved game to load (savegame.xml: %s)", result.description());
		return;
	}
	Engine::GetInstance().entityManager->DestroyAll();

	pugi::xml_node root = saveFile.child("savegame");
	for (pugi::xml_node entityNode = root.child("entities").child("entity"); entityNode; entityNode = entityNode.next_sibling("entity"))
	{
		CreateEntity(entityNode.attribute("name").as_string(), entityNode.attribute("x").as_float(), entityNode.attribute("y").as_float());
	}
}

//Pide una carga
void Scene::RequestLoad() {
	loadRequested = true;
}

// Called before quitting
bool Scene::CleanUp()
{
	LOG("Freeing scene");

	return true;
}
