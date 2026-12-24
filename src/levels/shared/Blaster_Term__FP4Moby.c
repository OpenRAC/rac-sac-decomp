/* Blaster_Term__FP4Moby -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Removes the glow of the blaster, ends the strafing of the player and destroys
 * the second blaster.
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
    char pad_00[0x58];
    BlasterState *state;            /* 0x58 */
};

typedef struct PLAYER PLAYER;

extern PLAYER *g_pActivePlayer;
extern void BlasterShared_KillBlasterGlow__FP15BlasterGlowVars(void *glow);
extern void PLAYER_SetAlwaysStrafe__FP6PLAYERb(PLAYER *player, int enabled);
extern void MOBY_DestroyMobyCompletely__FP4Mobyb(Moby *moby, int now);

void Blaster_Term__FP4Moby(Moby *self)
{
    BlasterState *state = self->state;

    BlasterShared_KillBlasterGlow__FP15BlasterGlowVars(state->glow);
    PLAYER_SetAlwaysStrafe__FP6PLAYERb(g_pActivePlayer, 0);
    if (state->second != 0) {
        MOBY_DestroyMobyCompletely__FP4Mobyb(state->second, 1);
    }
}
