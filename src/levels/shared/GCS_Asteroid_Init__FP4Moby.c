/* GCS_Asteroid_Init__FP4Moby -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Marks the asteroid and hides its model until it is launched.
 */

typedef struct Moby {
    char pad_00[0x4C];
    void *object; /* 0x4C */
    char pad_50[0x14];
    int flags; /* 0x64 */
} Moby;

extern void SetVisible__6ApeObjbT1(void *self, int visible, int recurse);

int GCS_Asteroid_Init__FP4Moby(Moby *moby)
{
    moby->flags |= 0x20;
    if (moby->object != 0) {
        SetVisible__6ApeObjbT1(moby->object, 0, 0);
    }
    return 1;
}
