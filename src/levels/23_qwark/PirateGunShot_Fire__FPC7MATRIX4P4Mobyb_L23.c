/* PirateGunShot_Fire__FPC7MATRIX4P4Mobyb -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a pirate gun shot at a matrix and stores its owner and whether it is
 * a fragment of an earlier shot.
 */

struct MATRIX4;
struct MobyType;

typedef struct PirateGunShotContent {
    struct Moby *owner;                 /* 0x00 */
    void *vtable;                       /* 0x04 */
    int field_08;                       /* 0x08 */
    float scale;                        /* 0x0C */
    unsigned char fragment;             /* 0x10 */
} PirateGunShotContent;

typedef struct Moby {
    char pad_00[0x58];
    PirateGunShotContent *content;      /* 0x58 */
} Moby;

extern struct MobyType *D_L23_0020C760;

extern Moby *MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(const struct MobyType *type,
    unsigned int uid, const struct MATRIX4 *mtx, unsigned int flags, void *data);

void PirateGunShot_Fire__FPC7MATRIX4P4Mobyb(const struct MATRIX4 *mtx, Moby *owner, int fragment)
{
    Moby *shot = MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(D_L23_0020C760, 0x32A7A692, mtx, 0xFF, 0);

    if (shot != 0) {
        PirateGunShotContent *content = shot->content;

        content->owner = owner;
        content->fragment = fragment;
    }
}
