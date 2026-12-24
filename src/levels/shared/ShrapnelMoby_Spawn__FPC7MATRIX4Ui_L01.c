/* ShrapnelMoby_Spawn__FPC7MATRIX4Ui -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a shrapnel moby of the registered type at the given matrix.
 */

struct Moby;
struct MobyType;
struct MATRIX4;

extern const struct MobyType *D_L01_0026C7D0;

extern struct Moby *MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(const struct MobyType *type, unsigned int uid, const struct MATRIX4 *mtx, unsigned int flags, void *data);

struct Moby *ShrapnelMoby_Spawn__FPC7MATRIX4Ui(const struct MATRIX4 *mtx, unsigned int uid)
{
    return MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(D_L01_0026C7D0, uid, mtx, 0xFF, 0);
}
