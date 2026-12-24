/* GCP_SetTarget__FP6PLAYER -- 32 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Selects the player's target with a zero second argument.
 */

typedef struct PLAYER PLAYER;

extern void PLAYER_SetTarget__FP6PLAYERf(PLAYER *player, float value);

void GCP_SetTarget__FP6PLAYER(PLAYER *self)
{
    PLAYER_SetTarget__FP6PLAYERf(self, 0.0f);
}
