/* OmniKeyForceField_CheckTurnOn__FP4Moby -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the force field should be on, judging by the lock it is linked
 * to, and hides the shared field object once that lock is open.
 */

struct ApeObj;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;            /* 0x30 */
} MobyType;

typedef struct ForceFieldParams {
    struct Moby *lock;          /* 0x00 */
} ForceFieldParams;

typedef struct ForceFieldState {
    char pad_00[0x68];
    unsigned char disabled;     /* 0x68 */
} ForceFieldState;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;             /* 0x40 */
    unsigned char form;         /* 0x44 */
    unsigned char mode;         /* 0x45 */
    char pad_46[0xE];
    ForceFieldParams *params;   /* 0x54 */
    ForceFieldState *state;     /* 0x58 */
} Moby;

extern struct ApeObj *D_L04_0028AAC4;
extern void SetVisible__6ApeObjbT1(struct ApeObj *self, int visible, int recurse);

int OmniKeyForceField_CheckTurnOn__FP4Moby(Moby *self)
{
    ForceFieldParams *params = self->params;

    if (self->state->disabled)
        return 0;
    if (params->lock->mode == 2 && D_L04_0028AAC4 != 0)
        SetVisible__6ApeObjbT1(D_L04_0028AAC4, 0, 0);
    if (params->lock->type->id != 0x1338F3CE)
        return params->lock->mode != 2;
    return 1;
}
