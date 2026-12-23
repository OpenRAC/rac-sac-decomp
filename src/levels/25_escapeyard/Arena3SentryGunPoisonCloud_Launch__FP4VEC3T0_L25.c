/* Arena3SentryGunPoisonCloud_Launch__FP4VEC3T0 -- 312 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a poison cloud at a position, starts its sound and gives it its target.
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

typedef struct PoisonCloudState {
    VEC3 target;                            /* 0x00 */
    char pad_0C[4];
    int sound;                              /* 0x10 */
} PoisonCloudState;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    char pad_40[5];
    unsigned char mode;                     /* 0x45 */
    char pad_46[0x12];
    PoisonCloudState *state;                    /* 0x58 */
} Moby;

extern const VEC3 G_AtVector;
extern const VEC3 G_UpVector;
extern const VEC3 G_LeftVector;

extern const struct SOUND_ASSET_HANDLE D_L25_003DAE88;

extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *m, int n);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const struct SOUND_ASSET_HANDLE *sound, float volume,
                                                                 float pitch, int follow, float range, int priority, int loop);

static __inline__ void SetMatrix(MATRIX4 *m, const VEC3 *forward, const VEC3 *up, const VEC3 *right, const VEC3 *pos)
{
    m->row[1].x = forward->x;
    m->row[1].y = forward->y;
    m->row[1].z = forward->z;
    m->row[2].x = up->x;
    m->row[2].y = up->y;
    m->row[2].z = up->z;
    m->row[0].x = right->x;
    m->row[0].y = right->y;
    m->row[0].z = right->z;
    m->row[3].x = pos->x;
    m->row[3].y = pos->y;
    m->row[3].z = pos->z;
    m->row[0].w = 0.0f;
    m->row[1].w = 0.0f;
    m->row[2].w = 0.0f;
    m->row[3].w = 1.0f;
}

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void Arena3SentryGunPoisonCloud_Launch__FP4VEC3T0(VEC3 *pos, VEC3 *target)
{
    MATRIX4 m;
    Moby *cloud;

    SetMatrix(&m, &G_AtVector, &G_UpVector, &G_LeftVector, pos);
    cloud = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x54F28E9B, 0x54F28E9B, &m, 0);
    if (cloud != 0) {
        PoisonCloudState *state = cloud->state;

        cloud->mode = 1;
        state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(cloud, &D_L25_003DAE88, 1.0f, 1.0f, 1, 1.0f, 0, 0);
        CopyVec3(&state->target, target);
    }
}
