/* Update__9JackDeathf -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps the player invulnerable while Jack dies and runs the usual update.
 */

struct JackDeath;

extern void PLAYER_SetInvulnerbilityTimer__Ff(float time);
extern void Update__11BasicGetHitf(struct JackDeath *self, float dt);

void Update__9JackDeathf(struct JackDeath *self, float dt)
{
    PLAYER_SetInvulnerbilityTimer__Ff(10000.0f);
    Update__11BasicGetHitf(self, dt);
}
