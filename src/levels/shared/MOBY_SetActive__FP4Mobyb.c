/* MOBY_SetActive__FP4Mobyb -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the active bit of an object, keeps the count of active objects of its type and
 * shows or hides its model.
 */

typedef struct MobyType {
    char pad_00[0x4C];
    unsigned short activeCount;         /* 0x4C */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                     /* 0x40 */
    char pad_44[0x8];
    void *object;                       /* 0x4C */
    char pad_50[0x14];
    unsigned int active : 1;            /* 0x64 */
    unsigned int flags : 31;
} Moby;

extern void SetVisible__6ApeObjbT1(void *self, int visible, int recurse);

void MOBY_SetActive__FP4Mobyb(Moby *moby, int active)
{
    if (moby->active != active && moby->type != 0) {
        if (active) {
            moby->type->activeCount++;
        } else {
            moby->type->activeCount--;
        }
    }
    if (moby->object != 0) {
        SetVisible__6ApeObjbT1(moby->object, active, 0);
    }
    moby->active = active;
}
