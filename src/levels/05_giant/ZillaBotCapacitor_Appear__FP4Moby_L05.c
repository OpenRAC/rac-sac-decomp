/* ZillaBotCapacitor_Appear__FP4Moby -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Brings the capacitor back: gives its linked moby the first form of the table, shows
 * it, clears the flags 0x10 and 0x20 of the capacitor, one after the other, and 0x20
 * of the moby. The result of the change of form is not used.
 */

struct ApeObj;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x6];
    struct ApeObj *object;          /* 0x4C */
    char pad_50[0x4];
    struct CapacitorParams *params; /* 0x54 */
    char pad_58[0xC];
    int flags;                      /* 0x64 */
} Moby;

typedef struct CapacitorParams {
    Moby *moby;                     /* 0x00 */
} CapacitorParams;

extern const unsigned int D_L05_002391F8[];
extern int MOBY_ChangeForm__FP4MobyUi(Moby *moby, unsigned int form);
extern void SetVisible__6ApeObjbT1(struct ApeObj *self, int visible, int recurse);

void ZillaBotCapacitor_Appear__FP4Moby(Moby *self)
{
    CapacitorParams *params = self->params;

    MOBY_ChangeForm__FP4MobyUi(params->moby, D_L05_002391F8[0]);
    self->flags &= ~0x10;
    self->flags &= ~0x20;
    params->moby->flags &= ~0x20;
    if (params->moby->object != 0) {
        SetVisible__6ApeObjbT1(params->moby->object, 1, 0);
    }
    self->mode = 1;
}
