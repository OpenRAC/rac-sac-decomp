/* Blaster_HasFired__FP4MobyScSc -- 200 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Uses up one round and starts the firing effects of the first or the second
 * blaster, then sets the mode that follows the shot.
 */

typedef struct Moby Moby;

/* State of the blaster: both guns, the light and the glow. */
typedef struct BlasterState {
    char pad_00[4];
    float field_04;                 /* 0x04 */
    unsigned int field_08;          /* 0x08 */
    Moby *second;                   /* 0x0C */
    char pad_10[0x58];
    char light[0x24];               /* 0x68 */
    char glow[0x28];                /* 0x8C */
    float timer;                    /* 0xB4 */
    char pad_B8[1];
    unsigned char field_B9;         /* 0xB9 */
} BlasterState;

struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    BlasterState *state;            /* 0x58 */
};

typedef struct GadgetData {
    char pad_00[0x5C];
    unsigned int level;             /* 0x5C */
    int ammo;                       /* 0x60 */
} GadgetData;

extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern void BlasterAkimbo_WeaponHasFired__FP4MobySc(Moby *self, signed char count);
extern void BlasterShared_WeaponHasFired__FP4MobyRUiP16BlasterLightVarsSc(Moby *self,
    unsigned int *sound, void *light, signed char count);

void Blaster_HasFired__FP4MobyScSc(Moby *self, signed char gun, signed char count)
{
    BlasterState *state = self->state;

    GADGET_GetData__FUi(2)->ammo--;
    state->field_04 = 15.0f * (1.0f / 25.0f);
    if (gun == 1 && state->second != 0) {
        BlasterAkimbo_WeaponHasFired__FP4MobySc(state->second, count);
        state->timer = 0.0f;
        self->mode = 6;
    } else {
        BlasterShared_WeaponHasFired__FP4MobyRUiP16BlasterLightVarsSc(self, &state->field_08,
            state->light, count);
        state->field_B9 = 0;
        state->timer = 1.0f / 25.0f;
        self->mode = 4;
    }
}
