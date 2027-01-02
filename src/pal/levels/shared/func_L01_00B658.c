/* func_L01_00B658 -- 1112 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Resets the camera driver: snaps every smoothed distance, height and
 * position to its goal, clears the blend state and recomputes the camera
 * position from the settled values.
 */

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct CamGoal {
    float value;
    float velocity;
    float goal;
    int unk_0C;
    int unk_10;
} CamGoal;

typedef struct Filter {
    float value;
    float velocity;
    float goal;
} Filter;

typedef struct FilterVec3 {
    Vec3 value;                     /* 0x00 */
    float velocity;                 /* 0x0C */
    Vec3 goal;                      /* 0x10 */
} FilterVec3;

typedef struct CamHistory {
    Vec3 current;                   /* 0x00 */
    Vec3 next;                      /* 0x0C */
    Vec3 previous;                  /* 0x18 */
    float unk_24;                   /* 0x24 */
    int unk_28;                     /* 0x28 */
} CamHistory;

typedef struct CamDriver {
    char pad_000[0x40];
    unsigned char bit_0 : 4;        /* 0x040 */
    unsigned char bit_4 : 1;
    unsigned char bit_5 : 1;
    unsigned char bit_6 : 1;
    unsigned char bit_7 : 1;
    unsigned char bit_8 : 1;
    unsigned char bit_9 : 1;
    unsigned char bit_10 : 6;
    unsigned char bit_16 : 1;
    Vec3 startDirection;            /* 0x044 */
    int unk_050;                    /* 0x050 */
    Vec3 left;                      /* 0x054 */
    Vec3 forward;                   /* 0x060 */
    Vec3 up;                        /* 0x06C */
    CamGoal height;                 /* 0x078 */
    CamGoal distance;               /* 0x08C */
    CamGoal unk_0A0;                /* 0x0A0 */
    CamGoal unk_0B4;                /* 0x0B4 */
    char pad_0C8[4];
    float length;                   /* 0x0CC */
    float baseLength;               /* 0x0D0 */
    float inverseLength;            /* 0x0D4 */
    float unk_0D8;                  /* 0x0D8 */
    float unk_0DC;                  /* 0x0DC */
    char pad_0E0[4];
    int unk_0E4;                    /* 0x0E4 */
    char pad_0E8[0x24];
    FilterVec3 target;              /* 0x10C */
    Filter unk_128;                 /* 0x128 */
    Filter unk_134;                 /* 0x134 */
    Filter unk_140;                 /* 0x140 */
    float unk_14C;                  /* 0x14C */
    char pad_150[8];
    Vec3 unk_158;                   /* 0x158 */
    char pad_164[8];
    CamHistory history;             /* 0x16C */
    Vec3 unk_198;                   /* 0x198 */
    Vec3 unk_1A4;                   /* 0x1A4 */
    char pad_1B0[0x34];
    CamGoal unk_1E4;                /* 0x1E4 */
    Filter unk_1F8;                 /* 0x1F8 */
    Filter unk_204;                 /* 0x204 */
    Filter unk_210;                 /* 0x210 */
    Filter unk_21C;                 /* 0x21C */
    Filter unk_228;                 /* 0x228 */
    FilterVec3 unk_234;             /* 0x234 */
    char pad_250[0x18];
    int unk_268;                    /* 0x268 */
    float unk_26C;                  /* 0x26C */
    float unk_270;                  /* 0x270 */
    float unk_274;                  /* 0x274 */
    char pad_278[0xC];
    float unk_284;                  /* 0x284 */
    float unk_288;                  /* 0x288 */
    char pad_28C[0x1C];
    float unk_2A8;                  /* 0x2A8 */
    float unk_2AC;                  /* 0x2AC */
    char pad_2B0[0x40];
    FilterVec3 unk_2F0;             /* 0x2F0 */
    Filter unk_30C;                 /* 0x30C */
    Filter unk_318;                 /* 0x318 */
    Filter unk_324;                 /* 0x324 */
    Vec3 unk_330;                   /* 0x330 */
    char pad_33C[0x18];
    float unk_354;                  /* 0x354 */
    float unk_358;                  /* 0x358 */
    Vec3 unk_35C;                   /* 0x35C */
    Vec3 unk_368;                   /* 0x368 */
    char pad_374[0x12C];
    Filter unk_4A0;                 /* 0x4A0 */
    char pad_4AC[0x1804];
    int unk_1CB0;                   /* 0x1CB0 */
    int unk_1CB4;                   /* 0x1CB4 */
} __attribute__((aligned(16))) CamDriver;

extern CamDriver D_L01_002D5BA0;
extern Vec3 G_ZeroVector;
extern Vec3 g_zeroVec3;
extern void VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3N22(Vec3 *outLeft, Vec3 *outUp, const Vec3 *at, const Vec3 *up,
                                                  const Vec3 *left);
extern float sqrtf(float x);
extern void func_L01_00A8B8(CamGoal *goal);
extern void func_L01_00A858(CamHistory *history);
extern void func_L01_00B2B0(float *outA, float *outB, float *outC, float a, float b, float c, float d);
extern void func_L01_00B538(Vec3 *position, Vec3 *direction, const Vec3 *target, float yaw, float pitch, float length);

#define ZERO_VEC3(v) \
    { \
        Vec3 *out = &(v); \
        out->x = out->y = out->z = 0.0f; \
    }

static __inline__ void CopyVec3(Vec3 *out, const Vec3 *in)
{
    float x = in->x;
    float y = in->y;
    float z = in->z;

    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void SetVec3(Vec3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void AddScaled(Vec3 *out, const Vec3 *a, const Vec3 *b, float scale)
{
    float x = b->x * scale;
    float y = b->y * scale;
    float z = b->z * scale;

    SetVec3(out, a->x + x, a->y + y, a->z + z);
}

static __inline__ void SnapFilter(Filter *filter)
{
    filter->value = filter->goal;
    filter->velocity = 0.0f;
}

static __inline__ void InitFilter(Filter *filter, float value)
{
    filter->goal = value;
    filter->value = value;
    filter->velocity = 0.0f;
}

static __inline__ void SnapFilterVec3(FilterVec3 *filter)
{
    filter->value = filter->goal;
    filter->velocity = 0.0f;
}

static __inline__ void InitFilterVec3(FilterVec3 *filter, const Vec3 *value)
{
    float x = value->x;
    float y = value->y;
    float z = value->z;

    SetVec3(&filter->goal, x, y, z);
    SetVec3(&filter->value, x, y, z);
    filter->velocity = 0.0f;
}

static __inline__ float Hypotenuse(float a, float b)
{
    return sqrtf(a * a + b * b);
}

void func_L01_00B658(void)
{
    CamDriver *cam = &D_L01_002D5BA0;
    Vec3 ahead;
    Vec3 position;
    float depth;

    cam->bit_4 = 0;
    cam->bit_5 = 0;
    cam->bit_7 = 1;
    cam->bit_8 = 0;
    cam->bit_9 = 1;
    cam->bit_16 = 0;
    CopyVec3(&cam->forward, &cam->startDirection);
    VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3N22(&cam->left, &cam->up, &cam->forward, &cam->up, &cam->left);
    cam->unk_050 = 0;
    func_L01_00A8B8(&cam->unk_0A0);
    func_L01_00A8B8(&cam->unk_0B4);
    func_L01_00A8B8(&cam->height);
    func_L01_00A8B8(&cam->distance);
    depth = cam->distance.value - 0.3f;
    cam->length = Hypotenuse(cam->height.value, depth);
    cam->baseLength = Hypotenuse(cam->height.value, depth);
    cam->inverseLength = 1.0f / cam->baseLength;
    cam->unk_14C = cam->unk_0A0.value;
    cam->unk_0DC = 0.5f * 25.0f;
    cam->unk_0E4 = 0;
    cam->unk_0D8 = 0.0f;
    CopyVec3(&cam->target.goal, &cam->history.previous);
    SnapFilterVec3(&cam->target);
    func_L01_00B2B0(&cam->unk_128.goal, &cam->unk_134.goal, &cam->unk_140.goal, cam->unk_0A0.goal, cam->unk_0B4.goal,
                    cam->height.goal, cam->distance.goal);
    SnapFilter(&cam->unk_128);
    SnapFilter(&cam->unk_134);
    SnapFilter(&cam->unk_140);
    ZERO_VEC3(cam->unk_158);
    func_L01_00A858(&cam->history);
    cam->unk_198 = cam->history.current;
    CopyVec3(&cam->unk_1A4, &G_ZeroVector);
    func_L01_00A8B8(&cam->unk_1E4);
    InitFilter(&cam->unk_204, 0.0f);
    InitFilter(&cam->unk_1F8, cam->unk_1E4.value);
    InitFilter(&cam->unk_210, 0.0f);
    InitFilter(&cam->unk_21C, cam->unk_128.goal);
    InitFilter(&cam->unk_228, 0.0f);
    AddScaled(&ahead, &cam->history.current, &cam->forward, 0.3f);
    cam->unk_234.goal = ahead;
    SnapFilterVec3(&cam->unk_234);
    cam->unk_268 = 0;
    cam->unk_26C = 0.0f;
    cam->unk_270 = 0.0f;
    cam->unk_274 = 0.0f;
    cam->unk_284 = 0.0f;
    cam->unk_288 = 0.0f;
    cam->unk_2A8 = 0.0f;
    cam->unk_2AC = 0.0f;
    InitFilterVec3(&cam->unk_2F0, &cam->target.value);
    InitFilter(&cam->unk_30C, cam->unk_128.value);
    InitFilter(&cam->unk_318, cam->unk_134.value);
    InitFilter(&cam->unk_324, cam->unk_140.value);
    SetVec3(&cam->unk_330, 0.0f, 0.0f, 0.0f);
    cam->unk_354 = cam->unk_0A0.value;
    cam->unk_358 = cam->unk_0B4.value;
    SnapFilter(&cam->unk_4A0);
    cam->unk_1CB0 = 0;
    cam->unk_1CB4 = 0;
    func_L01_00B538(&position, &cam->unk_35C, &ahead, cam->unk_0A0.value, cam->unk_0B4.value, cam->length);
    cam->unk_368 = g_zeroVec3;
}
