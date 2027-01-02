/* ShockRocket_UpdateStaticMod__FP4Moby -- 192 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Charges the static mod while the player moves and sets the volume of its
 * sound to the charge.
 */

typedef struct Owner {
    char pad_00[0x168];
    float speed; /* 0x168 */
} Owner;

typedef struct ShockRocketState {
    Owner *owner; /* 0x000 */
    char pad_04[0xC0];
    float charge; /* 0x0C4 */
    char pad_C8[0x16C];
    unsigned int sound; /* 0x234 */
} ShockRocketState;

typedef struct Moby {
    char pad_00[0x58];
    ShockRocketState *state; /* 0x58 */
} Moby;

typedef struct GadgetData {
    char pad_00[0x5C];
    unsigned int level; /* 0x5C */
} GadgetData;

extern const float D_L03_002D83B8[];

extern unsigned int GADGET_IsModInstalled__FUiUi(unsigned int gadget, unsigned int mod);
extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern void SOUND_SetVolume__FUif(unsigned int sound, float volume);

static __inline__ const float *Min(const float *a, const float *b)
{
    return *a < *b ? a : b;
}

static __inline__ void AddCharge(float *charge, const unsigned int *level)
{
    float full = 1.0f;
    float next = *charge + 1.0f / D_L03_002D83B8[*level];

    *charge = *Min(&full, &next);
}

void ShockRocket_UpdateStaticMod__FP4Moby(Moby *self)
{
    if (GADGET_IsModInstalled__FUiUi(5, 10)) {
        ShockRocketState *state = self->state;

        if (state->owner->speed > 0.1f * (1.0f / 25.0f)) {
            AddCharge(&state->charge, &GADGET_GetData__FUi(5)->level);
            SOUND_SetVolume__FUif(state->sound, state->charge);
        }
    }
}
