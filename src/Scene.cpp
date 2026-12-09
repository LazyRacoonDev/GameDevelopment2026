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

	//L04: TODO 3b: Instantiate the player using the entity manager
	player = std::dynamic_pointer_cast<Player>(Engine::GetInstance().entityManager->CreateEntity(EntityType::PLAYER));
	player->position = Vector2D(96, 96); //temporal, borrar mas tarde

	return ret;
}

// Called before the first frame
bool Scene::Start()
{

	Engine::GetInstance().audio->PlayMusic("Assets/Audio/Music/level-iv-339695.wav");

	//L06 TODO 3: Call the function to load the map. 
	Engine::GetInstance().map->Load("Assets/Maps/", "MapTemplate.tmx");
	
	for (const auto& spawn : Engine::GetInstance().map->spawnPoints) { //recorre la lista de spawns 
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
	if (player == nullptr) {
		return Vector2D(0, 0); //Por si player no esta inicializado
	}
	else {
		return player->position;
	}
}

// Called before quitting
bool Scene::CleanUp()
{
	LOG("Freeing scene");

	return true;
}
