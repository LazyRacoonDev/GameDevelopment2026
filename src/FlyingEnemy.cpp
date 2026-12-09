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
	pbody = Engine::GetInstance().physics->CreateCircle((int)position.getX(), (int)position.getY(), texH / 2, bodyType::DYNAMIC);

	// L08 TODO 7: Assign collider type
	pbody->ctype = ColliderType::ENEMY;
	pbody->listener = this;

	Engine::GetInstance().physics->SetGravityScale(pbody, 0.0f); 

	pathfinding = std::make_shared<Pathfinding>(); //se crea el path para enemigo volador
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

	Vector2D playerPos = Engine::GetInstance().scene->GetPlayerPosition();
	Vector2D playerTile = Engine::GetInstance().map->WorldToMap((int)playerPos.getX(), (int)playerPos.getY());
	Vector2D myTile = Engine::GetInstance().map->WorldToMap((int)position.getX(), (int)position.getY()); //variable para posicion del eemigo en tiles
	Vector2D targetTile = Vector2D(playerTile.getX(), playerTile.getY() - 4); //casilla objetivo para la avispa
	
	if (targetTile != lastPlayerTile || myTile != lastMyTile) { //da nuevo path si cambia la casilla objetivo
		ComputePathToPlayer(targetTile); 
		lastPlayerTile = targetTile;
		lastMyTile = myTile;
	}
	FollowPath(); //sigue el path calculado

	SDL_Rect frame{ 0,0,32,32 };
	Engine::GetInstance().render->DrawTexture(texture, x -texW / 2, y - texH / 2, &frame);

	if (Engine::GetInstance().physics->debug) { //si esta activo modo debug, dibuja pathfinding
		pathfinding->DrawPath();
	}

	return true;
}

bool FlyingEnemy::CleanUp()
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

bool FlyingEnemy::Destroy()
{
	LOG("Destroying flying enemy");
	active = false;
	Engine::GetInstance().entityManager->DestroyEntity(shared_from_this());
	return true;
}

void FlyingEnemy::OnCollision(PhysBody* physA, PhysBody* physB) {
}

//calcula el camino desde la avispa al objetivo
void FlyingEnemy::ComputePathToPlayer(Vector2D targetTile) { 
	Vector2D myTile = Engine::GetInstance().map->WorldToMap((int)position.getX(), (int)position.getY()); //obtiene la posicion del enemigo en tiles
	pathfinding->ResetPath(myTile); //resetea el pathfinding con la posicion 
	while (!pathfinding->frontierAStar.empty() && pathfinding->pathTiles.empty()) { //mientras haya nodos y no se haya encontrado el path, se repite hasta encontrar path
		pathfinding->PropagateAStar(ASTAR_HEURISTICS::MANHATTAN, targetTile); //continua el camino hasta que encuentra  player
	}
}

void FlyingEnemy::FollowPath() { //mueve la avispa hacia la siguiente casilla
	if (pathfinding->pathTiles.size() < 2) { //si no hay camino se para
		Engine::GetInstance().physics->SetLinearVelocity(pbody, 0.0f, 0.0f); //se para si no hay mas nodos
		return;
	}

	Vector2D nextTile = pathfinding->pathTiles[pathfinding->pathTiles.size() - 2]; //penultima casilla del camino es la que ha de ir
	Vector2D target = Engine::GetInstance().map->MapToWorld((int)nextTile.getX(), (int)nextTile.getY()); //posicion 
	target.setX(target.getX() + Engine::GetInstance().map->GetTileWidth() / 2); //corrección para apuntar al centro de la casilla y no al una esquina
	Vector2D direction = target - position; //vector del enemigo hacia  el centro de la siguiente
	Vector2D velocity = direction.normalized() * speed; //deja la dirección y la velocidad fija

	Engine::GetInstance().physics->SetLinearVelocity(pbody, velocity.getX(), velocity.getY());  //se mueve independientemente del framerate
}

void FlyingEnemy::Kill() {
	if (dead) {
		return;
	}
	dead = true;
	Engine::GetInstance().physics->DeletePhysBody(pbody);
	pbody = nullptr;
	active = false;
}