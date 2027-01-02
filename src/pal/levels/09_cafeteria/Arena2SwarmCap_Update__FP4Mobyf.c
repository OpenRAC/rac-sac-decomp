/* Arena2SwarmCap_Update__FP4Mobyf -- 1244 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Turns the lid of a swarm tube about its hinge: it opens and closes by itself, or follows the bolt that Ratchet cranks,
 * and it switches the swarm of its tube off once it is shut.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 row[4]; } MATRIX4;
typedef struct Moby Moby;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

typedef struct SwarmCapParams {
    Moby *bolt;                             /* 0x00 */
    Moby *spawner;                          /* 0x04 */
    unsigned int tube;                      /* 0x08 */
} SwarmCapParams;

typedef struct SwarmCapState {
    MATRIX4 matrix;                         /* 0x00 */
    float angle;                            /* 0x40 */
    unsigned int sound;                     /* 0x44 */
} SwarmCapState;

struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    char pad_40[5];
    unsigned char mode;                     /* 0x45 */
    char pad_46[0xE];
    SwarmCapParams *params;                 /* 0x54 */
    SwarmCapState *state;                   /* 0x58 */
    char pad_5C[8];
    int flags;                              /* 0x64 */
    char pad_68[4];
    unsigned int color;                     /* 0x6C */
    float timer;                            /* 0x70 */
};

typedef struct PLAYER {
    char pad_000[0xAB6];
    short field_AB6;                        /* 0xAB6 */
} PLAYER;

extern VEC3 g_zeroVec3;
extern PLAYER *g_pActivePlayer;
extern SOUND_ASSET_HANDLE D_L09_003D3778;
extern SOUND_ASSET_HANDLE D_L09_003D3780;

extern float sqrtf(float x);
extern void VEC_rotateMatrix4AroundAxis__FP7MATRIX4ffff(MATRIX4 *matrix, float x, float y, float z, float angle);
extern void BoltCrankBolt_Completed__FP4Mobyb(Moby *bolt, int completed);
extern void BoltCrankBolt_Incomplete__FP4Moby(Moby *bolt);
extern void Arena2SwarmSpawner_Deactivate__FP4MobyUi(Moby *self, unsigned int index);
extern void MOBY_StopSound__FUi(unsigned int handle);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SOUND_ASSET_HANDLE *h, float vol, float pitch, int b, float dist, unsigned char c, int d);
extern int RATCHET_IsBoltcranking__Fv(void);
extern Moby *RATCHET_GetBoltcrankingMoby__Fv(void);
extern float RATCHET_GetBoltcrankingProgress__Fv(void);
extern unsigned int COLOR_Lerp__FUiUif(unsigned int from, unsigned int to, float t);

#define DEGREES(d) ((d) * 3.14159265f / 180.0f)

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

static __inline__ void CopyVec(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void Scale(VEC3 *out, const VEC3 *in, float scale)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

static __inline__ void Normalize(VEC3 *out, const VEC3 *in)
{
    Scale(out, in, 1.0f / Length(in));
}

void Arena2SwarmCap_Update__FP4Mobyf(Moby *self, float dt)
{
    SwarmCapState *state = self->state;
    SwarmCapParams *params = self->params;
    VEC3 saved;
    VEC3 axis;
    int cranked;

    /* The lid starts from its closed placement and turns about its own origin. */
    CopyMatrix(&self->matrix, &state->matrix);
    CopyVec(&saved, (const VEC3 *)&self->matrix.row[3]);
    CopyVec((VEC3 *)&self->matrix.row[3], &g_zeroVec3);
    Normalize(&axis, (const VEC3 *)&self->matrix.row[2]);
    cranked = 0;
    VEC_rotateMatrix4AroundAxis__FP7MATRIX4ffff(&self->matrix, axis.x, axis.y, axis.z, state->angle);
    CopyVec((VEC3 *)&self->matrix.row[3], &saved);

    self->timer += dt;
    switch (self->mode) {
    case 1:
        if (params->bolt->mode != 2)
            BoltCrankBolt_Completed__FP4Mobyb(params->bolt, 1);
        self->color = 0xFF0000FF;
        break;
    case 4:
        state->angle -= DEGREES(360.0f) * (1.0f / 50.0f);
        if (state->angle < 0.0f) {
            state->angle = 0.0f;
            Arena2SwarmSpawner_Deactivate__FP4MobyUi(params->spawner, params->tube);
            self->mode = 1;
            MOBY_StopSound__FUi(state->sound);
            MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L09_003D3780, 1.0f, 1.0f, 1, 1.0f, 0, 0);
        }
        break;
    case 5:
        state->angle += DEGREES(360.0f) * (1.0f / 50.0f);
        if (state->angle > DEGREES(160.0f)) {
            params->bolt->flags &= ~0x20;
            state->angle = DEGREES(160.0f);
            self->mode = 2;
            MOBY_StopSound__FUi(state->sound);
        }
        break;
    case 7:
        state->angle += DEGREES(36.0f) * (1.0f / 50.0f);
        if (state->angle > DEGREES(160.0f)) {
            state->angle = DEGREES(160.0f);
            self->mode = 2;
            MOBY_StopSound__FUi(state->sound);
            break;
        }
    case 6:
        if (state->angle <= DEGREES(75.0f)) {
            self->mode = 4;
            BoltCrankBolt_Completed__FP4Mobyb(params->bolt, 0);
            if (RATCHET_IsBoltcranking__Fv() && RATCHET_GetBoltcrankingMoby__Fv() == params->bolt)
                g_pActivePlayer->field_AB6 = 0;
            break;
        }
    case 2:
        BoltCrankBolt_Incomplete__FP4Moby(params->bolt);
        cranked = 1;
        if (self->timer > 1.0f)
            self->timer = 0.0f;
        self->color = COLOR_Lerp__FUiUif(0xFF00FF00, 0xFF005500, self->timer);
        break;
    case 3:
        state->angle = DEGREES(160.0f);
        self->color = 0xFF000000;
        break;
    }

    if (cranked && RATCHET_IsBoltcranking__Fv() && RATCHET_GetBoltcrankingMoby__Fv() == params->bolt) {
        float progress = RATCHET_GetBoltcrankingProgress__Fv();

        state->angle = DEGREES(160.0f) - progress * (DEGREES(160.0f) - DEGREES(75.0f)) * 10.0f;
        if (self->mode != 6 && progress > 0.0f) {
            state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L09_003D3778, 1.0f, 1.0f, 1, 1.0f, 0, 0);
            self->mode = 6;
        }
    } else if (self->mode == 6) {
        MOBY_StopSound__FUi(state->sound);
        self->mode = 7;
    }
}
