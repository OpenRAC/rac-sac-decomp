/* HighStakesGBArena_StartChallenge__FiP4MobyPFv_v -- 604 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts one arena challenge: removes the mobys of the previous one, clones those of
 * the new one onto their spawn points and gives the camera back its own settings.
 * Challenge 99 has nothing to fight and only calls the completion function.
 */

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct Moby Moby;

typedef struct MobyClass {
    char pad_00[0x28];
    void (*moved)(Moby *moby);      /* 0x28 */
} MobyClass;

typedef struct MobyType {
    char pad_00[0x10];
    MobyClass *funcs;               /* 0x10 */
} MobyType;

struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
};

typedef struct ArenaParams {
    char pad_00[0x5C];
    Moby *original;                 /* 0x5C */
    MATRIX4 *spawnPoints[1];        /* 0x60 */
} ArenaParams;

typedef struct ArenaState {
    char pad_00[0xC];
    void (*completed)(void);        /* 0x0C */
    Moby *starter;                  /* 0x10 */
    Moby *enemies[1];               /* 0x14 */
} ArenaState;

typedef struct ArenaRef {
    Moby *moby;                     /* 0x00 */
} ArenaRef;

extern ArenaRef D_L15_0025986C;
extern const unsigned int D_L15_00298678[];

extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern Moby *LEVEL_CloneMoby__FP4Moby(Moby *moby);
extern void CAMDRIVER_RestoreDistance__Fif16CamPropertyBlend(int camera, float time, int blend);
extern void CAMDRIVER_RestoreHeight__Fif16CamPropertyBlend(int camera, float time, int blend);
extern void CAMDRIVER_RestoreElevation__Fif16CamPropertyBlend(int camera, float time, int blend);
extern void CAMDRIVER_RestoreTargetLookUp__Fif16CamPropertyBlend(int camera, float time, int blend);

static __inline__ void CopyMatrix(MATRIX4 *dst, const MATRIX4 *src)
{
    dst->row[2].x = src->row[2].x;
    dst->row[2].y = src->row[2].y;
    dst->row[2].z = src->row[2].z;
    dst->row[2].w = src->row[2].w;
    dst->row[0].x = src->row[0].x;
    dst->row[0].y = src->row[0].y;
    dst->row[0].z = src->row[0].z;
    dst->row[0].w = src->row[0].w;
    dst->row[1].x = src->row[1].x;
    dst->row[1].y = src->row[1].y;
    dst->row[1].z = src->row[1].z;
    dst->row[1].w = src->row[1].w;
    dst->row[3].x = src->row[3].x;
    dst->row[3].y = src->row[3].y;
    dst->row[3].z = src->row[3].z;
    dst->row[3].w = src->row[3].w;
}

void HighStakesGBArena_StartChallenge__FiP4MobyPFv_v(int challenge, Moby *starter, void (*completed)(void))
{
    ArenaState *state;
    ArenaParams *params;
    unsigned int i;
    unsigned int j;

    if (challenge == 99) {
        if (completed != 0)
            completed();
        return;
    }

    D_L15_0025986C.moby->mode = 1;
    state = D_L15_0025986C.moby->state;
    params = D_L15_0025986C.moby->params;
    state->completed = completed;
    state->starter = starter;
    if (D_L15_0025986C.moby->phase != 0xFF) {
        for (i = 0; i < D_L15_00298678[D_L15_0025986C.moby->phase]; i++) {
            if (state->enemies[i] != 0)
                MOBY_DestroyMoby__FP4MobybN21(state->enemies[i], 1, 1, 1);
            state->enemies[i] = 0;
        }
    }
    D_L15_0025986C.moby->phase = challenge;
    for (j = 0; j < D_L15_00298678[challenge]; j++) {
        state->enemies[j] = LEVEL_CloneMoby__FP4Moby(params->original);
        CopyMatrix(&state->enemies[j]->matrix, params->spawnPoints[j]);
        state->enemies[j]->type->funcs->moved(state->enemies[j]);
    }
    CAMDRIVER_RestoreDistance__Fif16CamPropertyBlend(0, 1.0f, 3);
    CAMDRIVER_RestoreHeight__Fif16CamPropertyBlend(0, 1.0f, 3);
    CAMDRIVER_RestoreElevation__Fif16CamPropertyBlend(0, 1.0f, 3);
    CAMDRIVER_RestoreTargetLookUp__Fif16CamPropertyBlend(0, 1.0f, 3);
}
