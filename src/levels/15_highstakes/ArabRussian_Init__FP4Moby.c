/* ArabRussian_Init__FP4Moby -- 164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shows the mesh group of the chosen character, the Arab or the Russian,
 * registers the moby as its instance and installs the animation callback.
 */

typedef struct Moby Moby;

typedef struct Sub {
    char pad_00[0xB0];
    void (*postAnim)(Moby *moby);   /* 0xB0 */
} Sub;

typedef struct ArabRussianParams {
    unsigned char variant;      /* 0x00 */
} ArabRussianParams;

typedef struct ArabRussianState {
    void *effects;              /* 0x00 */
} ArabRussianState;

struct Moby {
    char pad_00[0x48];
    Sub *sub;                   /* 0x48 */
    char pad_4C[8];
    ArabRussianParams *params;  /* 0x54 */
    ArabRussianState *state;    /* 0x58 */
    char pad_5C[0x18];
    unsigned short drawFlags;   /* 0x74 */
};

extern Moby *D_L15_00258EC8;
extern Moby *D_L15_00258ECC;

extern void MOBY_SetGroupVisibilityMask__FPUsUcb(unsigned short *mask, unsigned char group, int flag);
extern void ArabRussian_PostAnimCallback__FP4Moby(Moby *self);

int ArabRussian_Init__FP4Moby(Moby *self)
{
    ArabRussianParams *params = self->params;
    ArabRussianState *state = self->state;

    MOBY_SetGroupVisibilityMask__FPUsUcb(&self->drawFlags, 1, params->variant == 0);
    MOBY_SetGroupVisibilityMask__FPUsUcb(&self->drawFlags, 2, params->variant != 0);
    *(params->variant ? &D_L15_00258EC8 : &D_L15_00258ECC) = self;
    state->effects = 0;
    self->sub->postAnim = ArabRussian_PostAnimCallback__FP4Moby;
    return 1;
}
