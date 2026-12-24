/* GooShrapnel_Spawn__FPC7MATRIX4UiUi -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a goo shrapnel moby at the matrix and stores the splash it makes when
 * it explodes. Returns the moby, or 0 when none could be created.
 */

struct MobyType;
struct MATRIX4;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;                 /* 0x45 */
} Moby;

extern struct MobyType *D_L27_0020BDFC;
extern Moby *MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(const struct MobyType *type, unsigned int uid, const struct MATRIX4 *mtx, unsigned int flags, void *data);

Moby *GooShrapnel_Spawn__FPC7MATRIX4UiUi(const struct MATRIX4 *mtx, unsigned int form, unsigned int splash)
{
    Moby *moby = MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(D_L27_0020BDFC, form, mtx, 0xFF, 0);

    if (moby == 0) {
        return 0;
    }
    moby->mode = splash;
    return moby;
}
