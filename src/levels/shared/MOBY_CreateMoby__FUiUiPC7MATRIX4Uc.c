/* MOBY_CreateMoby__FUiUiPC7MATRIX4Uc -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up a moby type by id and creates a moby of that type, or returns
 * null when the type is not loaded.
 */

struct Moby;
struct MobyType;
struct MATRIX4;

extern struct MobyType *MOBY_GetType__FUi(unsigned int id);
extern struct Moby *MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(const struct MobyType *type, unsigned int uid,
                                                                  const struct MATRIX4 *mtx, unsigned int flags,
                                                                  void *data);

struct Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int id, unsigned int uid, const struct MATRIX4 *mtx,
                                                unsigned char flags)
{
    struct MobyType *type;

    type = MOBY_GetType__FUi(id);
    if (type) {
        return MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(type, uid, mtx, flags, 0);
    }
    return 0;
}
