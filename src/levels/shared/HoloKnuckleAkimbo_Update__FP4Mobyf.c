/* HoloKnuckleAkimbo_Update__FP4Mobyf -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Per-frame update of the second holo-knuckle: hides it while the player is
 * disguised and updates its hologram.
 */

typedef struct PLAYER PLAYER;

typedef struct ANIM_Manipulator {
    char pad_00[0x34];
} ANIM_Manipulator;

typedef struct AkimboState {
    PLAYER *player;                 /* 0x00 */
    unsigned int holoState;         /* 0x04 */
    unsigned char holoShape;        /* 0x08 */
    float holoSize;                 /* 0x0C */
    int holo[16];                   /* 0x10 */
    int numHolo;                    /* 0x50 */
    ANIM_Manipulator hand;          /* 0x54 */
    ANIM_Manipulator fist;          /* 0x88 */
} AkimboState;

typedef struct Moby {
    char pad_00[0x58];
    AkimboState *state;             /* 0x58 */
    char pad_5C[0x08];
    int flags;                      /* 0x64 */
} Moby;

extern PLAYER *g_pActivePlayer;
extern const char D_L01_002AC2C0[];             /* punch animation settings */

extern int CLANK_IsDisguised__FP6PLAYER(PLAYER *player);
extern void HoloKnuckles_UpdateHolo__FP4MobyRUiRUcRfPC20ClankPunchAnimConfigP16ANIM_ManipulatorT5(Moby *self, unsigned int *state, unsigned char *shape, float *size, const void *config, ANIM_Manipulator *a, ANIM_Manipulator *b);

void HoloKnuckleAkimbo_Update__FP4Mobyf(Moby *self, float dt)
{
    AkimboState *state = self->state;

    if (CLANK_IsDisguised__FP6PLAYER(g_pActivePlayer)) {
        self->flags |= 0x20;
    } else {
        self->flags &= ~0x20;
    }
    HoloKnuckles_UpdateHolo__FP4MobyRUiRUcRfPC20ClankPunchAnimConfigP16ANIM_ManipulatorT5(self, &state->holoState, &state->holoShape, &state->holoSize, D_L01_002AC2C0, &state->hand, &state->fist);
    if (state->holoState == 0) {
        state->numHolo = 0;
    }
}
