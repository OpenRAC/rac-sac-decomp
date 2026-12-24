/* HoloDisguise_PostAnimCallback__FP4Moby -- 684 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps the disguise on the player. While it appears the player fades out; once
 * it breaks, confetti bursts from random bones and rings are emitted.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct DisguiseState {
    char pad_00[0x10];
    void *effects;                 /* 0x10 */
} DisguiseState;

typedef struct Moby {
    MATRIX4 matrix;                /* 0x00 */
    char pad_40[5];
    unsigned char mode;            /* 0x45 */
    char pad_46[0x12];
    DisguiseState *state;          /* 0x58 */
    char pad_5C[0xC];
    unsigned int fadeColor;        /* 0x68 */
    char pad_6C[4];
    float timer;                   /* 0x70 */
} Moby;

typedef struct PLAYER {
    MATRIX4 matrix;                /* 0x000 */
    char pad_040[0x220];
    Moby *moby;                    /* 0x260 */
} PLAYER;

typedef struct Confetti_ConeEmitter {
    VEC3 pos;                      /* 0x00 */
    float field_0C;                /* 0x0C */
    float field_10;                /* 0x10 */
    VEC3 direction;                /* 0x14 */
    float spread;                  /* 0x20 */
    const void *config;            /* 0x24 */
    const void *colors;            /* 0x28 */
    int colorCount;                /* 0x2C */
} Confetti_ConeEmitter;

extern PLAYER *g_pActivePlayer;
extern float D_L01_0026BD58;
extern float D_L01_0026BD5C;
extern char D_L01_0026BCF8[];
extern char D_L01_002AC220[];
extern int D_L01_0026BCF4;

extern int rand(void);
extern unsigned int MOBY_GetBoneCount__FPC4Moby(const Moby *moby);
extern void MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(const Moby *moby, VEC3 *out, unsigned int bone, int a, int b);
extern void EmitParticles__FiPC20Confetti_ConeEmitteriff(int system, const Confetti_ConeEmitter *emitter, int count, float a, float b);
extern void HoloDisguise_EmitRings__FP4Moby(Moby *moby);
extern void PostAnimCallback__21EffectCallbackManagerP4Moby(void *self, Moby *moby);

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *in)
{
    out->row[2].x = in->row[2].x;
    out->row[2].y = in->row[2].y;
    out->row[2].z = in->row[2].z;
    out->row[2].w = in->row[2].w;
    out->row[0].x = in->row[0].x;
    out->row[0].y = in->row[0].y;
    out->row[0].z = in->row[0].z;
    out->row[0].w = in->row[0].w;
    out->row[1].x = in->row[1].x;
    out->row[1].y = in->row[1].y;
    out->row[1].z = in->row[1].z;
    out->row[1].w = in->row[1].w;
    out->row[3].x = in->row[3].x;
    out->row[3].y = in->row[3].y;
    out->row[3].z = in->row[3].z;
    out->row[3].w = in->row[3].w;
}

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ int RandomInt(int count)
{
    if (count != 0) {
        return rand() % count;
    }
    return 0;
}

void HoloDisguise_PostAnimCallback__FP4Moby(Moby *self)
{
    DisguiseState *state = self->state;
    PLAYER *player = g_pActivePlayer;

    CopyMatrix(&self->matrix, &player->matrix);
    if (self->mode == 1) {
        D_L01_0026BD5C = (D_L01_0026BD58 - 0.01f) * (self->timer * 1.25f) + 0.01f;
        if (D_L01_0026BD5C > D_L01_0026BD58) {
            D_L01_0026BD5C = D_L01_0026BD58;
        }
        player->moby->fadeColor =
            ((unsigned int)((D_L01_0026BD58 - D_L01_0026BD5C) * 255.0f) << 24) | 0xFFFFFF;
    } else if (self->mode == 3) {
        Confetti_ConeEmitter emitter;
        unsigned int boneCount = MOBY_GetBoneCount__FPC4Moby(self);
        unsigned int count = boneCount * 0.5f;
        unsigned int i;

        emitter.field_0C = 0.0f;
        emitter.field_10 = 0.0f;
        emitter.spread = 0.85f;
        emitter.config = D_L01_0026BCF8;
        emitter.colors = D_L01_002AC220;
        emitter.colorCount = 3;
        CopyVec3(&emitter.direction, (VEC3 *)&self->matrix.row[1]);
        for (i = 0; i < count; i++) {
            MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(self, &emitter.pos, RandomInt(boneCount - 1) + 1, 1, 0);
            EmitParticles__FiPC20Confetti_ConeEmitteriff(D_L01_0026BCF4, &emitter, 10, 0.0f, 0.0f);
        }
        HoloDisguise_EmitRings__FP4Moby(self);
        self->mode = 4;
        return;
    }
    PostAnimCallback__21EffectCallbackManagerP4Moby(&state->effects, self);
}
