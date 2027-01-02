/* Arena3SentryGunMissile_Launch__FPC4VEC3T0b -- 424 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Creates a missile pointing backwards at a position and sets up the reticle that marks
 * its target on the ground.
 */

typedef struct VEC3 {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float z;                                /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float z;                                /* 0x08 */
    float w;                                /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                            /* 0x00 */
} MATRIX4;

typedef struct ReticleParams {
    float spin[2];                          /* 0x00 */
    float size[2];                          /* 0x08 */
    unsigned int color[4];                  /* 0x10 */
} ReticleParams;

typedef struct MissileState {
    float targetX;                          /* 0x00 */
    float targetZ;                          /* 0x04 */
    float field_08;                         /* 0x08 */
    float field_0C;                         /* 0x0C */
    char reticle[0x28];                     /* 0x10 */
    ReticleParams reticleParams;            /* 0x38 */
    unsigned char field_58;                 /* 0x58 */
} MissileState;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    char pad_40[5];
    unsigned char mode;                     /* 0x45 */
    char pad_46[0x12];
    MissileState *state;                    /* 0x58 */
} Moby;

extern const VEC3 G_AtVector;
extern const VEC3 G_UpVector;
extern const VEC3 G_LeftVector;

extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *m, int n);
extern int Reticle_Init__FP7Reticle11ReticleTypeUiUiPC13ReticleParams(void *reticle, int type, unsigned int a, unsigned int b,
                                                                      const ReticleParams *params);

static __inline__ void SetMatrix(MATRIX4 *m, const VEC3 *forward, const VEC3 *up, const VEC3 *right, const VEC3 *pos, float scale)
{
    m->row[1].x = -forward->x * scale;
    m->row[1].y = -forward->y * scale;
    m->row[1].z = -forward->z * scale;
    m->row[2].x = up->x * scale;
    m->row[2].y = up->y * scale;
    m->row[2].z = up->z * scale;
    m->row[0].x = right->x * scale;
    m->row[0].y = right->y * scale;
    m->row[0].z = right->z * scale;
    m->row[3].x = pos->x;
    m->row[3].y = pos->y;
    m->row[3].z = pos->z;
    m->row[0].w = 0.0f;
    m->row[1].w = 0.0f;
    m->row[2].w = 0.0f;
    m->row[3].w = 1.0f;
}

Moby *Arena3SentryGunMissile_Launch__FPC4VEC3T0b(const VEC3 *pos, const VEC3 *target, int flag)
{
    MATRIX4 m;
    Moby *missile;

    SetMatrix(&m, &G_AtVector, &G_UpVector, &G_LeftVector, pos, 1.3f);
    missile = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0xA874E45A, 0xA874E45A, &m, 0);
    if (missile != 0) {
        MissileState *state = missile->state;

        state->targetX = target->x;
        state->targetZ = target->z;
        state->field_08 = 0.0f;
        state->field_0C = 0.0f;
        state->reticleParams.spin[0] = 1.2566371f * (1.0f / 50.0f);
        state->reticleParams.spin[1] = 1.2566371f * (1.0f / 50.0f);
        state->reticleParams.size[0] = 4.0f;
        state->reticleParams.size[1] = 4.0f;
        state->reticleParams.color[0] = 0x7700FFFF;
        state->reticleParams.color[1] = 0x7700FFFF;
        state->reticleParams.color[2] = 0x7700FFFF;
        state->reticleParams.color[3] = 0x7700FFFF;
        Reticle_Init__FP7Reticle11ReticleTypeUiUiPC13ReticleParams(state->reticle, 7, 0x19, 0x1A, &state->reticleParams);
        state->field_58 = flag;
    }
    return missile;
}
