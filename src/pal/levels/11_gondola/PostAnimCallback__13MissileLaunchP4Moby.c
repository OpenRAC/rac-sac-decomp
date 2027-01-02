/* PostAnimCallback__13MissileLaunchP4Moby -- 508 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Late in the launch animation Jack releases both missiles, one from each
 * of two bones, pointing against the first axis of the bone. The second waits
 * longer and gets the first as its target.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct MATRIX4 {
    float right[4];                 /* 0x00 */
    float up[4];                    /* 0x10 */
    float forward[4];               /* 0x20 */
    VEC3 pos;                       /* 0x30 */
    float unk_3C;                   /* 0x3C */
} MATRIX4;

typedef struct Moby {
    char pad_00[0x46];
    unsigned char phase;            /* 0x46 */
} Moby;

typedef struct MissileLaunchData {
    Moby *missile;                  /* 0x00 */
} MissileLaunchData;

typedef struct StateContext {
    char pad_00[0xC];
    MissileLaunchData *data;        /* 0x0C */
} StateContext;

typedef struct MissileLaunch {
    char pad_00[0x4];
    StateContext *context;          /* 0x04 */
} MissileLaunch;

extern const unsigned int D_L11_002C5D68[2];
extern float g_FudgeOffFloor;

extern float sqrtf(float x);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(const Moby *moby, MATRIX4 *matrix,
    unsigned int bone, int flag, int t);
extern Moby *JackMissile_Launch__FPC4VEC3T0fP4Moby(const VEC3 *pos, const VEC3 *direction,
    float waitTime, Moby *target);

static __inline__ void SetLength(VEC3 *out, const VEC3 *in, float length)
{
    float scale = length / sqrtf(in->x * in->x + in->y * in->y + in->z * in->z);

    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

void PostAnimCallback__13MissileLaunchP4Moby(MissileLaunch *self, Moby *moby)
{
    if (moby->phase == 0 && MOBY_GetMobyAnimTime__FPC4Moby(moby) >= 3.16666675f) {
        MissileLaunchData *data = self->context->data;
        MATRIX4 bone;
        VEC3 direction;

        MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(moby, &bone, D_L11_002C5D68[0], 1, 1);
        bone.pos.y += g_FudgeOffFloor;
        SetLength(&direction, (const VEC3 *)bone.right, -1.0f);
        data->missile = JackMissile_Launch__FPC4VEC3T0fP4Moby(&bone.pos, &direction, 0.0f, 0);

        MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(moby, &bone, D_L11_002C5D68[1], 1, 1);
        SetLength(&direction, (const VEC3 *)bone.right, -1.0f);
        JackMissile_Launch__FPC4VEC3T0fP4Moby(&bone.pos, &direction, 75.0f, data->missile);
        moby->phase = 1;
    }
}
