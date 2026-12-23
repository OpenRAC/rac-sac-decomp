/* Begin__16BoltThief_Hoover -- 280 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts sucking up bolts: picks how long to do it, places the two suction
 * volumes in front of the thief and plays the opening animation.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 right, up, forward, pos; } MATRIX4;

typedef struct HooverParams {
    char pad_00[0x44];
    float minTime;                    /* +0x44 */
    float maxTime;                    /* +0x48 */
    char pad_4C[0x14];
    float magnetRadius;               /* +0x60 */
} HooverParams;

typedef struct BoltThiefContent {
    char pad_00[0xC4];
    int unk_C4;                       /* +0xC4 */
} BoltThiefContent;

typedef struct Moby {
    MATRIX4 matrix;                   /* +0x00 */
    char pad_40[0x14];
    HooverParams *params;             /* +0x54 */
    BoltThiefContent *content;        /* +0x58 */
} Moby;

/* The two suction volumes, each from a start to an end point. */
typedef struct HooverData {
    VEC3 start2;                      /* +0x00 */
    VEC3 start1;                      /* +0x0C */
    VEC3 end2;                        /* +0x18 */
    VEC3 end1;                        /* +0x24 */
    float timer;                      /* +0x30 */
    unsigned char done;               /* +0x34 */
} HooverData;

typedef struct StateMachine {
    char pad_00[0xC];
    HooverData *data;                 /* +0x0C */
    Moby *moby;                       /* +0x10 */
} StateMachine;

typedef struct BoltThief_Hoover {
    int unk_00;
    StateMachine *machine;            /* +0x04 */
} BoltThief_Hoover;

extern const VEC3 D_L16_002B7710;
extern const VEC3 D_L16_002B7720;
extern const VEC3 D_L16_002B7730;
extern const VEC3 D_L16_002B7740;
extern int rand(void);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int restart, int loop, float time);

static __inline__ float RandomRange(float min, float max)
{
    float range = max - min;

    return min + range * (rand() * (1.0f / 2147483648.0f));
}

static __inline__ void ResetTimer(HooverData *data, const HooverParams *params)
{
    if (params->maxTime != 0.0f)
        data->timer = RandomRange(params->minTime, params->maxTime);
    else
        data->timer = 1.0f;
}

void Begin__16BoltThief_Hoover(BoltThief_Hoover *self)
{
    Moby *moby = self->machine->moby;
    HooverData *data = self->machine->data;

    ResetTimer(data, moby->params);
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&data->start1, &moby->matrix, &D_L16_002B7710);
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&data->start2, &moby->matrix, &D_L16_002B7720);
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&data->end1, &moby->matrix, &D_L16_002B7730);
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&data->end2, &moby->matrix, &D_L16_002B7740);
    data->done = 0;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 4, 0.125f, 0, 1, 0.0f);
}
