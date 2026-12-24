/* PowerupShared_Spawn__FUiUiPC7MATRIX4 -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the moby type for the first id and spawns the powerup with the
 * second id and the transform.
 *
 * Returns the new moby.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_07D098.c.
 */

struct Moby;
struct MobyType;
struct MATRIX4;

extern struct MobyType *MOBY_GetType__FUi(unsigned int id);
extern struct Moby *PowerupShared_Spawn__FPC8MobyTypeUiPC7MATRIX4(struct MobyType *type,
    unsigned int id, const struct MATRIX4 *transform);

struct Moby *PowerupShared_Spawn__FUiUiPC7MATRIX4(unsigned int typeId, unsigned int id,
    const struct MATRIX4 *transform)
{
    return PowerupShared_Spawn__FPC8MobyTypeUiPC7MATRIX4(MOBY_GetType__FUi(typeId), id, transform);
}
