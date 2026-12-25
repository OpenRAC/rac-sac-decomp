/* GCP_IsStunned__FP6PLAYER -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reports whether the player is in the stunned state.
 */

typedef struct PLAYER PLAYER;

extern int GCP_GetState__FP16GiantClankPlayer(PLAYER *self);

int GCP_IsStunned__FP6PLAYER(PLAYER *self)
{
    return GCP_GetState__FP16GiantClankPlayer(self) == 12;
}
