/* GadgetBotHelm_Spawn__FPC7MATRIX4Ui -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a gadgebot helm at the given matrix.
 */

struct MobyType;
struct MATRIX4;
struct Moby;

extern struct MobyType *D_L20_002069F4;
extern struct Moby *MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(const struct MobyType *type, unsigned int uid, const struct MATRIX4 *mtx, unsigned int flags, void *data);

struct Moby *GadgetBotHelm_Spawn__FPC7MATRIX4Ui(const struct MATRIX4 *mtx, unsigned int uid)
{
    return MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(D_L20_002069F4, uid, mtx, 0xFF, 0);
}
