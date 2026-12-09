#include "Engine.h"
#include "Textures.h"
#include "Audio.h"
#include "Input.h"
#include "Render.h"
#include "Scene.h"
#include "Log.h"
#include "Physics.h"
#include "EntityManager.h"
#include "WalkingEnemy.h"

WalkingEnemy::WalkingEnemy() : Entity(EntityType::WALKING_ENEMY)
{
	name = "walkingEnemy";
}

WalkingEnemy::~WalkingEnemy() {}

bool WalkingEnemy::Awake() {
	return true;
}

bool WalkingEnemy::Start() {

	//initilize textures
	texture = Engine::GetInstance().textures->Load("Assets/Textures/enemies/walking/walkingenemy_move.png");
	texW = 32;
	texH = 32;

	// L08 TODO 4: Add a physics to an item - initialize the physics body
	pbody = Engine::GetInstance().physics->CreateCircle((int)position.getX(), (int)position.getY(), texH / 2, bodyType::DYNAMIC);

	// L08 TODO 7: Assign collider type
	pbody->ctype = ColliderType::ENEMY;
	pbody->listener = this;

	pathfinding = std::make_shared<Pathfinding>(); //se crea el path para el enemigo 
	pathfinding->groundOnly = true; //para que solo camine por el suelo
	return true;
}

bool WalkingEnemy::Update(float dt)
{
	if (!active) return true;

	// L08 TODO 4: Add a physics to an item - update the position of the object from the physics.  
	int x, y;
	pbody->GetPosition(x, y);
	position.setX((float)x);
	position.setY((float)y);

	Vector2D playerPos = Engine::GetInstance().scene->GetPlayerPosition();
	Vector2D playerTile = Engine::GetInstance().map->WorldToMap((int)playerPos.getX(), (int)playerPos.getY());
	Vector2D myTile = Engine::GetInstance().map->WorldToMap((int)position.getX(), (int)position.getY()); //variable para posicion del eemigo en tiles
	Vector2D targetTile = playerTile;

	while (pathfinding->IsWalkable((int)targetTile.getX(), (int)targetTile.getY() + 1)) { //hace objetivo el suelo debajo del jugador
		targetTile.setY(targetTile.getY() + 1); 
	}

	if (lastPlayerTile != targetTile || myTile != lastMyTile) { //da nuevo path si cambia la casilla objetivo
		ComputePathToPlayer(targetTile);
		lastPlayerTile = targetTile;
		lastMyTile = myTile;
	}
	FollowPath(); //sigue el path calculado

	SDL_Rect frame{ 0,0,32,32 };
	Engine::GetInstance().render->DrawTexture(texture, x - texW / 2, y - texH / 2, &frame);

	if (Engine::GetInstance().physics->debug) { //si esta activo modo debug, dibuja pathfinding
		pathfinding->DrawPath();
	}

	return true;
}

bool WalkingEnemy::CleanUp()
{

	if (pathfinding != nullptr) { //limpia pathfinding
		pathfinding->CleanUp();
	}

	if (pbody != nullptr) {
		Engine::GetInstance().physics->DeletePhysBody(pbody);
	}
	Engine::GetInstance().textures->UnLoad(texture);

	return true;
}

bool WalkingEnemy::Destroy()
{
	LOG("Destroying walking enemy");
	active = false;
	Engine::GetInstance().entityManager->DestroyEntity(shared_from_this());
	return true;
}

void WalkingEnemy::OnCollision(PhysBody* physA, PhysBody* physB) {
}

//calcula el camino desde el champiñon al objetivo (targetTile)
void WalkingEnemy::ComputePathToPlayer(Vector2D targetTile) {
	Vector2D myTile = Engine::GetInstance().map->WorldToMap((int)position.getX(), (int)position.getY()); //obtiene la posicion del enemigo en tiles
	pathfinding->ResetPath(myTile); //resetea el pathfinding con la posicion 
	while (!pathfinding->frontierAStar.empty() && pathfinding->pathTiles.empty()) { //mientras haya nodos y no se haya encontrado el path, se repite hasta encontrar path
		pathfinding->PropagateAStar(ASTAR_HEURISTICS::MANHATTAN, targetTile); //continua el camino hasta targetTile
	}
}

void WalkingEnemy::FollowPath() { //mueve la hacia la siguiente casilla
	if (pathfinding->pathTiles.size() < 2) { 
		Engine::GetInstance().physics->SetXVelocity(pbody, 0.0f); // cae y deja de moverse
		return;
	}

	Vector2D nextTile = pathfinding->pathTiles[pathfinding->pathTiles.size() - 2]; //penultima casilla del camino es la que ha de ir
	Vector2D target = Engine::GetInstance().map->MapToWorld((int)nextTile.getX(), (int)nextTile.getY()); //posicion 
	target.setX(target.getX() + Engine::GetInstance().map->GetTileWidth() / 2); //corrección para apuntar al centro de la casilla y no al una esquina

	float dx = target.getX() - position.getX();
	float vx = 0.0f;

	if (dx > 2) {
		vx = speed;
		Engine::GetInstance().physics->SetXVelocity(pbody, vx);
	}
	else if (dx < -2) {
		vx = -speed;
		Engine::GetInstance().physics->SetXVelocity(pbody, vx);
	}
	
}

void WalkingEnemy::Kill() {
	if (dead ) {
		return;
	}
	dead = true;
	Engine::GetInstance().physics->DeletePhysBody(pbody);
	pbody = nullptr;
	active = false;
}