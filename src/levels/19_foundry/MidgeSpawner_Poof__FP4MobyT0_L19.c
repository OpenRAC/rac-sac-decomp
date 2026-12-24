/* MidgeSpawner_Poof__FP4MobyT0 -- 172 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the spawner's poof effect on a new midge, with its sound, and makes the spawner busy.
 */

typedef struct Moby Moby;
typedef struct EffectCallback EffectCallback;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

typedef struct EffectCallbackVtbl {
    char pad_00[0x18];
    short attachDelta;              /* 0x18 */
    short attachIndex;              /* 0x1A */
    int (*attach)(void *self, Moby *moby); /* 0x1C */
} EffectCallbackVtbl;

struct EffectCallback {
    char pad_00[8];
    const EffectCallbackVtbl *vtbl; /* 0x08 */
    Moby *spawner;                  /* 0x0C */
};

typedef struct SpawnerState {
    char pad_00[8];
    EffectCallback poof;            /* 0x08 */
    Moby *midge;                    /* 0x18 */
} SpawnerState;

struct Moby {
    char pad_00[0x58];
    SpawnerState *state;            /* 0x58 */
    char pad_5C[0x14];
    float timer;                    /* 0x70 */
};

extern char D_L19_003BF198[];
extern int DetachEffect__14EffectCallbackP4Moby(EffectCallback *self, Moby *moby);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SOUND_ASSET_HANDLE *h,
    float vol, float pitch, int b, float dist, unsigned char c, int d);

static __inline__ void StartPoof(EffectCallback *poof, Moby *spawner, Moby *midge)
{
    poof->spawner = spawner;
    poof->vtbl->attach((char *)poof + poof->vtbl->attachDelta, midge);
}

void MidgeSpawner_Poof__FP4MobyT0(Moby *self, Moby *midge)
{
    SpawnerState *state = self->state;

    if (state->midge != 0) {
        DetachEffect__14EffectCallbackP4Moby(&state->poof, state->midge);
    }
    state->midge = midge;
    StartPoof(&state->poof, self, midge);
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self,
        (const SOUND_ASSET_HANDLE *)D_L19_003BF198, 1.0f, 1.0f, 1, 1.0f, 0, 0);
    self->timer = 1.0f;
}
