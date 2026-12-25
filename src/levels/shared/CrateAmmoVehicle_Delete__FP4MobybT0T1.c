/* CrateAmmoVehicle_Delete__FP4MobybT0T1 -- 196 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destroys a vehicle ammo crate, or hides it and refreshes its collision attributes.
 *
 * Adapted from rac-sac-decomp src/levels/shared/CrateHealthVehicle_Delete__FP4MobybT1.c.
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

typedef struct CrateCommonContent {
    char pad_00[0xC];
    unsigned short attributes;  /* 0x0C */
} CrateCommonContent;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;             /* 0x40 */
    unsigned char form;         /* 0x44 */
    unsigned char mode;         /* 0x45 */
    char pad_46[0x12];
    CrateCommonContent *state;     /* 0x58 */
    char pad_5C[8];
    unsigned int flags;         /* 0x64 */
} Moby;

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

void CrateAmmoVehicle_Delete__FP4MobybT0T1(Moby *self, int flag, Moby *powerup, int destroy)
{
    if (destroy) {
        VehicleSection_RemoveDynamicMoby__FP4Moby(self);
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
    } else {
        self->mode = 3;
        self->state->attributes = GetAttributes(self) | 8;
    }
}
