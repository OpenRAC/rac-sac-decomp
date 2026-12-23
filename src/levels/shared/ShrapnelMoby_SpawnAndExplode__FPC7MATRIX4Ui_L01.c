/* ShrapnelMoby_SpawnAndExplode__FPC7MATRIX4Ui -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Spawns a shrapnel object at the given matrix and sets it off at once.
 * Returns 1, or 0 when nothing could be spawned.
 */

typedef struct MATRIX4 MATRIX4;
typedef struct Moby Moby;

extern Moby *ShrapnelMoby_Spawn__FPC7MATRIX4Ui(const MATRIX4 *matrix, unsigned int id);
extern void ShrapnelMoby_Explode__FP4Moby(Moby *moby);

int ShrapnelMoby_SpawnAndExplode__FPC7MATRIX4Ui(const MATRIX4 *matrix, unsigned int id)
{
    Moby *moby = ShrapnelMoby_Spawn__FPC7MATRIX4Ui(matrix, id);

    if (moby == 0) {
        return 0;
    }
    ShrapnelMoby_Explode__FP4Moby(moby);
    return 1;
}
