/* CrateChunkController_EmitChunks__FPC7MATRIX49CrateType -- 700 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Throws the chunks of a broken crate: each shrapnel form of the crate type starts at a
 * corner of the crate with a random outward velocity and faces the way it flies.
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
    VEC4 right;                 /* 0x00 */
    VEC4 up;                    /* 0x10 */
    VEC4 forward;               /* 0x20 */
    VEC4 pos;                   /* 0x30 */
} MATRIX4;

typedef struct ChunkBasis {
    VEC3 up;                    /* 0x00 */
    VEC3 left;                  /* 0x0C */
    VEC3 forward;               /* 0x18 */
} ChunkBasis;

typedef struct CrateChunkForms {
    int count;                  /* 0x00 */
    int forms[4];               /* 0x04 */
} CrateChunkForms;

typedef struct ChunkCorner {
    float x;
    float z;
} ChunkCorner;

typedef struct CrateChunkTroupe {
    char pad_00[0x30C];
    int nextCorner;             /* 0x30C */
} CrateChunkTroupe;

extern const CrateChunkForms D_L01_002AB658[];
extern const ChunkCorner D_L01_002AB6C0[4];
extern CrateChunkTroupe g_crateChunkController;

extern int rand(void);
extern float sqrtf(float x);
extern void VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(VEC3 *up, VEC3 *left, const VEC3 *dir, const VEC4 *refUp, const VEC4 *refLeft);
extern void LWSHRAPNEL_Emit__FP17LWSHRAPNEL_TroupeiPC4VEC3N42f(CrateChunkTroupe *troupe, int form, const VEC3 *pos, const VEC3 *velocity, const VEC3 *up, const VEC3 *left, const VEC3 *dir, float scale);

/* Value between two limits for a rand() result. */
#define RAND_RANGE(r, lo, hi) ((r) * (((hi) - (lo)) * (1.0f / 2147483648.0f)) + (lo))
#define PER_FRAME(x) ((x) * (1.0f / 50.0f))

static __inline__ void Normalize(VEC3 *out, const VEC3 *in)
{
    float scale = 1.0f / sqrtf(in->x * in->x + in->y * in->y + in->z * in->z);

    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

static __inline__ void Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

/* Basis of a chunk that flies along dir, with the crate's axes as reference. */
static __inline__ void LookAt(VEC3 *up, VEC3 *left, VEC3 *forward, const VEC3 *dir, const MATRIX4 *matrix)
{
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(up, left, dir, &matrix->up, &matrix->right);
    Copy(forward, dir);
}

void CrateChunkController_EmitChunks__FPC7MATRIX49CrateType(const MATRIX4 *matrix, int type)
{
    const CrateChunkForms *chunks = &D_L01_002AB658[type];
    const int *it = chunks->forms;
    float randX = rand();
    const int *end = it + chunks->count;

    for (;;) {
        VEC3 local;
        VEC3 velocity;
        VEC3 offset;
        VEC3 pos;
        VEC3 dir;
        ChunkBasis basis;
        int form = *it;
        const ChunkCorner *corner = &D_L01_002AB6C0[g_crateChunkController.nextCorner++ & 3];
        float randY = rand();
        float randZ = rand();

        Set(&local,
            RAND_RANGE(randX, PER_FRAME(1.0f), PER_FRAME(3.4f)) * corner->x,
            RAND_RANGE(randY, PER_FRAME(4.0f), PER_FRAME(10.0f)),
            RAND_RANGE(randZ, PER_FRAME(1.0f), PER_FRAME(3.4f)) * corner->z);
        VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(&velocity, matrix, &local);
        offset.x = local.x * (0.25f * 50.0f);
        offset.y = 1.0f;
        offset.z = local.z * (0.25f * 50.0f);
        VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&pos, matrix, &offset);
        Normalize(&dir, &velocity);
        LookAt(&basis.up, &basis.left, &basis.forward, &dir, matrix);
        LWSHRAPNEL_Emit__FP17LWSHRAPNEL_TroupeiPC4VEC3N42f(&g_crateChunkController, form, &pos, &velocity, &basis.up, &basis.left, &basis.forward, 1.0f);
        it++;
        if (it == end) {
            break;
        }
        randX = rand();
    }
}
