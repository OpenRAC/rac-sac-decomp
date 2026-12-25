/* KillEffect__12ClankSnapperP4Moby -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Forwards the kill effect to another virtual method of the snapper.
 */

struct Moby;
struct ClankSnapper;

typedef struct SnapperVtbl {
    char pad_00[0x20];
    short effectDelta;          /* 0x20 */
    short effectIndex;          /* 0x22 */
    int (*effect)(struct ClankSnapper *self, struct Moby *moby); /* 0x24 */
} SnapperVtbl;

typedef struct ClankSnapper {
    char pad_00[0x8];
    const SnapperVtbl *vtbl;    /* 0x08 */
} ClankSnapper;

int KillEffect__12ClankSnapperP4Moby(ClankSnapper *self, struct Moby *moby)
{
    const SnapperVtbl *vtbl = self->vtbl;

    return vtbl->effect((ClankSnapper *)((char *)self + vtbl->effectDelta), moby);
}
