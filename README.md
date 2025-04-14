# A01_TankGame

FIT2096 - Games Programming Assignment 1

## Notes
### Week 2 Extension Task
- As the player is unable to stack powerups (Shrink 50% then 50% again) the rune will just be removed without effect if the player attempts to use two powerups. This could be refined so that the item isn't removed, however for for the assignment purpose a simpler implementation was chosen.

### Week 3 Extension Task
- Added separate classes for LoopingMoveableTankActor and ReversingMoveableTankActor. Although they are simple classes (looping actor has no differences), I thought that it would be better for differentiation.
- Added logic to avoid repeating waypoints.
- Commented out Super::Tick(DeltaTime) to prevent an increase in speed for reversing tank.

### Week 4 Extension Task
- Chose to alter the BasicEnemyActor instead of TurretActor as BasicEnemyActor was being spawned, therefore I did have to repeat some code I could have pulled.
- Was unable to complete tasks 2 and 3 :(