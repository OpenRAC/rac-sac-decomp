/* OperaLaserQwark_Stop__Fv -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stops the firing laser Qwark: ends the eye effect on the player, empties the
 * charge and stops its sound.
 */

/* Base of the effects a moby draws with itself. */
typedef struct EffectCallback {
    struct EffectCallback *previous;    /* 0x00 */
    struct EffectCallback *next;        /* 0x04 */
    const void *vtable;                 /* 0x08 */
} EffectCallback;

typedef struct QwarkLaserEyes {
    EffectCallback base;            /* 0x000 */
    char pad_0C[0x140];
} QwarkLaserEyes;

typedef struct OperaLaserQwarkState {
    float energy;                   /* 0x000 */
    QwarkLaserEyes eyes;            /* 0x004 */
    int sound;                      /* 0x150 */
    unsigned char stopped;          /* 0x154 */
} OperaLaserQwarkState;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0x11];
    OperaLaserQwarkState *state;    /* 0x58 */
    char pad_5C[0x14];
    float timer;                    /* 0x70 */
} Moby;

extern Moby *D_L18_00214250;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
} PLAYER;

/* The holder of the player in control. */
typedef struct PlayerRef {
    PLAYER *player;                 /* 0x00 */
} PlayerRef;

extern PlayerRef g_pActivePlayer;
typedef struct SoundHandle {
    int id;                         /* 0x00 */
} SoundHandle;

extern SoundHandle G_invalidSoundHandle;
extern void KillEffect__14QwarkLaserEyesP4Moby(QwarkLaserEyes *self, Moby *moby);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stopNow);

void OperaLaserQwark_Stop__Fv(void)
{
    Moby *self = D_L18_00214250;

    if (self != 0) {
        OperaLaserQwarkState *state = self->state;

        if (self->mode == 1) {
            self->timer = 0.0f;
            KillEffect__14QwarkLaserEyesP4Moby(&state->eyes, g_pActivePlayer.player->moby);
            state->energy = 0.0f;
            self->mode = 0;
            self->phase = 1;
            state->stopped = 1;
            if (SOUND_IsHandleValid__FUi(state->sound)) {
                SOUND_StopPositionalSound__FUib(state->sound, 0);
                state->sound = G_invalidSoundHandle.id;
            }
        }
    }
}
