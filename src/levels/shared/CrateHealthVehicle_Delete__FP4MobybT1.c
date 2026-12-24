/* CrateHealthVehicle_Delete__FP4MobybT1 -- 236 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells the power-up inside the crate that its parent is gone, then either
 * destroys the crate or hides it and refreshes its collision attributes.
 */

typedef struct MobyForm {
    char pad_00[0xC];
    int field_0C;               /* 0x0C */
    int field_10;               /* 0x10 */
    int field_14;               /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;            /* 0x04 */
    char pad_08[0x43];
    unsigned char field_4B;     /* 0x4B */
} MobyType;

struct Moby;

typedef struct CrateHealthVehicleState {
    char pad_00[0xC];
    unsigned short attributes;  /* 0x0C */
    char pad_0E[0x16];
    struct Moby *powerup;       /* 0x24 */
} CrateHealthVehicleState;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;             /* 0x40 */
    unsigned char form;         /* 0x44 */
    unsigned char mode;         /* 0x45 */
    char pad_46[0x12];
    CrateHealthVehicleState *state;     /* 0x58 */
    char pad_5C[8];
    unsigned int flags;         /* 0x64 */
} Moby;

extern void PowerupHealthVehicle_ParentDestroyed__FP4Moby(Moby *powerup);
extern void VehicleSection_RemoveDynamicMoby__FP4Moby(Moby *moby);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

/* Collision attributes of a moby for its current form. */
static __inline__ unsigned int GetAttributes(Moby *moby)
{
    MobyForm *form = &moby->type->forms[moby->form];
    unsigned int base = moby->flags & 0x1420;
    unsigned int plain = base | 1;
    unsigned int attributes = base | 0x81;

    if (form->field_0C == 0) {
        attributes = plain;
    }
    if (form->field_10 != 0) {
        attributes |= 0x100;
    }
    if (form->field_14 != 0) {
        attributes |= 0x200;
    }
    if (moby->type->field_4B == 1) {
        attributes |= 0x800;
    }
    if ((moby->flags >> 3) & 1) {
        attributes |= 0x400;
    }
    return attributes;
}

void CrateHealthVehicle_Delete__FP4MobybT1(Moby *self, int flag, int destroy)
{
    CrateHealthVehicleState *state = self->state;

    if (state->powerup != 0) {
        PowerupHealthVehicle_ParentDestroyed__FP4Moby(state->powerup);
    }
    state->powerup = 0;
    if (destroy) {
        VehicleSection_RemoveDynamicMoby__FP4Moby(self);
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
    } else {
        self->mode = 3;
        state->attributes = GetAttributes(self) | 8;
    }
}
