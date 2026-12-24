/* HenchbotDynamite_ModifyJoints__FP4Moby -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shrinks the fuse joint as the fuse burns down.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct DynamiteState {
    char pad_00[0x3C];
    VEC3 fuseScale;         /* 0x3C */
    char pad_48[4];
    VEC3 velocity;          /* 0x4C */
    float gravity;          /* 0x58 */
    float floorHeight;      /* 0x5C */
    float invFuseTime;      /* 0x60 */
    unsigned char mode;     /* 0x64 */
    int sound;              /* 0x68 */
} DynamiteState;

struct Moby;

typedef int (*HitFn)(struct Moby *moby, float damage, int a, int b, const VEC3 *source, const VEC4 *direction, struct Moby *attacker);

typedef struct MobyType {
    char pad_00[0x20];
    HitFn hit;              /* 0x20 */
} MobyType;

typedef struct Moby {
    VEC4 right;             /* 0x00 */
    VEC4 up;                /* 0x10 */
    VEC4 forward;           /* 0x20 */
    VEC4 pos;               /* 0x30 */
    MobyType *type;         /* 0x40 */
    char pad_44[0x14];
    DynamiteState *state;   /* 0x58 */
    char pad_5C[0x14];
    float fuseTime;         /* 0x70 */
} Moby;

static __inline__ void SetVector(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

void HenchbotDynamite_ModifyJoints__FP4Moby(Moby *moby)
{
    DynamiteState *state = moby->state;
    float scale = moby->fuseTime * state->invFuseTime * -0.99f + 1.0f;

    SetVector(&state->fuseScale, scale, scale, scale);
}
