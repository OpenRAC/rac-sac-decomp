/* Spawner_Spawn__FUi -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/frontend/FRONTEND_0036D8.c.
 */

typedef struct Moby Moby;

Moby *LEVEL_CloneMoby__FUi(unsigned int id);

Moby *Spawner_Spawn__FUi(unsigned int id)
{
    return LEVEL_CloneMoby__FUi(id);
}
