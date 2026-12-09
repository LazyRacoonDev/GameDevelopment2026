# PlatformGame
#### 2D Platformer Video game made for Game Development in college. It currently has 2 types of enemies, 2 flying and 2 walking, they use A*pathfinding over a navigation layer on the map and have few interactions with the player. It has 2 checkpoints and a few coins to pick up.
#### Made by: Hugo Castaño Cuéllar
---
## Controls
#### Movement: AD + Space.
#### ESC: Close game.
#### T: Teleports to last respawn point.
#### F5: Save game.
#### F6: Load save.

## Debug:
#### H: Show/Hide debug panel.
#### F9: Show collisions and pathfinding from enemies.
#### F10: Enable/Disable God Mode.
#### F11: Lock game to 30 FPS.

## Implemented Functionalities
### Flying Enemy:
- Flies over the player, 4 tiles up.
- Can be jumped on to kill (will change in future releases).
- Touching it from below does damage to player.
### Walking Enemy:
- Pathfinds the player if a suitable path is found.
- Can be jumped on to kill.
- Being touched by it does damage to player.
### Pathfinding:
- Collisions layer is used for it.
- Tile 49 (platform) is blocked to everyone, tile 50 (spikes) is only allowed for flying enemy.
- A* algorithm that gets destination as parameter.
- Recalculated when enemy moves or objective tile changes.
### Checkpoints: 
- 2 checkpoints added.
- When player touches it they become active and player will be transported back when it dies or respawns.
### Save/Load:
- F5 saves all entities (position and type) to a .xml.
- F6 destroys everything and recreates all of the info in the file.
- Dead enemies and picked coins are not saved.
- Touching a checkpoint autosaves.

## Design Choices:
- PropagateAStar repeats itself until it finds the path in one frame.
- If player or enemy don't move, A* will not change.
- GroundOnly for walking enemy, it can fall from platforms but it can't jump.
- IsGround apart from IsWalkable so that walking enemy doesn't walk on void/spikes.
- When you kill an enemy, it gives you a small boost up like in Mario Bros (for fun :D)

## Future additions:
- More behaviours on enemies.  They only follow player now.
- Sounds need to be added.
- Enemy death effects.
- Player and enemy animations, sprites are in Assets folder, they have to be implemented.
- Score system.
- Maybe power-ups?

## Known Errors:
- If player is below a platform and that platform covers the tile that is 4 tiles above player, flying enemies will lose path.
    - Fix: If the tile is blocked, search a tile above it and wait for a new path to be made.
- Checkpoint state doesn't get saved between loads.
    - Fix: Add feature to the xml.
- Lives don't change. When you load you will have 3 lives again.
    - Fix: Add feature to xml.
- Walking enemies stay still if the player is on a higher platform or behind spikes.
    - Fix: Adding  a jump movement to reach player or other behaviour patterns when player is not reachable.

## Project:
**Project:** https://github.com/LazyRacoonDev/GameDevelopment2026
