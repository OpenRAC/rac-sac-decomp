/* GCSMEGAROCK_PatrolStateEnter__FPv -- 328 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the patrol: remembers the current position, places the closed path of four
 * points in the world and computes the curve between each pair of points.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX3 {
    VEC3 row[3];
} MATRIX3;

typedef struct MATRIX43 {
    VEC3 row[4];
} MATRIX43;

typedef struct Cubic3D {
    VEC3 c[4];
} Cubic3D;

typedef struct PathPoint {
    VEC3 pos;                   /* 0x00 */
    VEC3 tangent;               /* 0x0C */
    Cubic3D curve;              /* 0x18 */
} PathPoint;

typedef struct ConfigPoint {
    VEC3 pos;                   /* 0x00 */
    VEC3 tangent;               /* 0x0C */
    float unk_18;
} ConfigPoint;

typedef struct Config {
    char pad_00[0x58];
    ConfigPoint point[4];       /* 0x58 */
} Config;

typedef struct Actor {
    char pad_000[0xC];
    VEC3 startPos;              /* 0x00C */
    int unk_018;
    int unk_01C;
    char pad_020[0x1C];
    PathPoint path[5];          /* 0x03C */
    char pad_1A4[0x28];
    VEC3 pos;                   /* 0x1CC */
    char pad_1D8[0x3CC];
    Config *config;             /* 0x5A4 */
} Actor;

extern float D_L24_003A3078[];
extern void VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(VEC3 *out, const MATRIX43 *m, const VEC3 *v);
extern void VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(VEC3 *out, const MATRIX3 *m, const VEC3 *v);
extern void MU_CalcHermiteCubic__FP7Cubic3DPC4VEC3N31(Cubic3D *out, const VEC3 *p0, const VEC3 *t0, const VEC3 *p1, const VEC3 *t1);

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void GCSMEGAROCK_PatrolStateEnter__FPv(void *object)
{
    Actor *actor = object;
    Config *config = actor->config;

    actor->unk_018 = 0;
    actor->unk_01C = 0;
    CopyVec3(&actor->startPos, &actor->pos);
    {
        int i;
        for (i = 0; i < 4; i++) {
            VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(&actor->path[i].pos, (const MATRIX43 *)D_L24_003A3078, &config->point[i].pos);
            VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(&actor->path[i].tangent, (const MATRIX3 *)D_L24_003A3078, &config->point[i].tangent);
        }
    }
    VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(&actor->path[4].pos, (const MATRIX43 *)D_L24_003A3078, &config->point[0].pos);
    VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(&actor->path[4].tangent, (const MATRIX3 *)D_L24_003A3078, &config->point[0].tangent);
    {
        int i;
        for (i = 0; i < 4; i++) {
            MU_CalcHermiteCubic__FP7Cubic3DPC4VEC3N31(&actor->path[i].curve, &actor->path[i].pos, &actor->path[i].tangent,
                                                      &actor->path[i + 1].pos, &actor->path[i + 1].tangent);
        }
    }
}
