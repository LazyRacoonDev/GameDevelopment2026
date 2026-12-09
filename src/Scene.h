#pragma once

#include "Module.h"
#include "Player.h"

struct SDL_Texture;

class Scene : public Module
{
public:

	Scene();

	// Destructor
	virtual ~Scene();

	// Called before render is available
	bool Awake();

	// Called before the first frame
	bool Start();

	// Called before all Updates
	bool PreUpdate();

	// Called each loop iteration
	bool Update(float dt);

	// Called before all Updates
	bool PostUpdate();

	// Called before quitting
	bool CleanUp();

	Vector2D GetPlayerPosition();

	void SaveState(); //así el jugador puede llamar a la funcion

	void RequestLoad();

private:

	std::shared_ptr<Entity> CreateEntity(const std::string& name, float x, float y);

	bool helpMenu = false; //variable para menu ayuda

	void LoadState();

	//Marca para cargar partida
	bool loadRequested = false;
};