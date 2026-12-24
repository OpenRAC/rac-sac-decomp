/* JackHat_CalcPath__FP4MobyPC4VEC3PC4VEC2T1T2 -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the start tangent of the hat's path from a flat direction, downwards for
 * the throw and upwards for the bounces, then calculates the path.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC2 { float x, y; } VEC2;

typedef struct Cubic { float a, b, c, d; } Cubic;
typedef struct Cubic3D { Cubic x, y, z; } Cubic3D;

/* What a thrown hat keeps. */
typedef struct JackHat {
    Cubic3D path;               /* 0x00 */
    VEC2 endStep;               /* 0x30 */
    char ribbon[0x1C];          /* 0x38 */
    struct Moby *target;        /* 0x54 */
    struct Moby *owner;         /* 0x58 */
    float height;               /* 0x5C */
    float field_60;             /* 0x60 */
    float speed;                /* 0x64 */
    float timeScale;            /* 0x68 */
    float field_6C;             /* 0x6C */
    int leadTime;               /* 0x70 */
    int sound;                  /* 0x74 */
    VEC3 axis;                  /* 0x78 */
    float rotation[4];          /* 0x84 */
    int life;                   /* 0x94 */
} JackHat;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x04];
    struct MobyType *type;             /* 0x40 */
    unsigned char form;         /* 0x44 */
    unsigned char mode;         /* 0x45 */
    unsigned char phase;        /* 0x46 */
    char pad_47[0x0D];
    void *params;               /* 0x54 */
    JackHat *state;             /* 0x58 */
    char pad_5C[0x14];
    float timer;                /* 0x70 */
} Moby;

extern const float D_L11_002C5A80[];
extern void JackHat_CalcPath__FP4MobyPC4VEC3N21PC4VEC2(Moby *moby, const VEC3 *start, const VEC3 *startTangent, const VEC3 *end, const VEC2 *endDir);

void JackHat_CalcPath__FP4MobyPC4VEC3PC4VEC2T1T2(Moby *moby, const VEC3 *start, const VEC2 *startDir, const VEC3 *end, const VEC2 *endDir)
{
    VEC3 tangent;
    float reach = D_L11_002C5A80[moby->mode];

    tangent.x = reach * startDir->x;
    tangent.z = reach * startDir->y;
    if (moby->mode == 0)
        tangent.y = -4.0f;
    else
        tangent.y = 4.0f;
    JackHat_CalcPath__FP4MobyPC4VEC3N21PC4VEC2(moby, start, &tangent, end, endDir);
}
