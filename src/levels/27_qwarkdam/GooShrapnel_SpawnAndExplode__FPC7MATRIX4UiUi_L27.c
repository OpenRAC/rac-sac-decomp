/* GooShrapnel_SpawnAndExplode__FPC7MATRIX4UiUi -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Spawns a goo shrapnel object at the given matrix and sets it off at once.
 * Returns 1, or 0 when nothing could be spawned.
 */

typedef struct MATRIX4 MATRIX4;
typedef struct Moby Moby;

extern Moby *GooShrapnel_Spawn__FPC7MATRIX4UiUi(const MATRIX4 *matrix, unsigned int id, unsigned int gooId);
extern void GooShrapnel_Explode__FP4Moby(Moby *moby);

int GooShrapnel_SpawnAndExplode__FPC7MATRIX4UiUi(const MATRIX4 *matrix, unsigned int id, unsigned int gooId)
{
    Moby *moby = GooShrapnel_Spawn__FPC7MATRIX4UiUi(matrix, id, gooId);

    if (moby == 0) {
        return 0;
    }
    GooShrapnel_Explode__FP4Moby(moby);
    return 1;
}
