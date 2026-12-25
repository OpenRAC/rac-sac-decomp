/* Level06Box_HandleFallDamage__FP4Moby -- 1080 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the creatures below a falling box and damages them: the player is pushed
 * aside, the others are destroyed in the way that suits their type.
 * The number of creatures found is tested twice before the loop.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct MobyType {
    char pad_00[0x20];
    void *unk_20;                   /* 0x20 */
    char pad_24[0xC];
    unsigned int id;                /* 0x30 */
} MobyType;

typedef struct Level06Box {
    char pad_000[0x1B8];
    VEC3 velocity;                  /* 0x1B8 */
    char pad_1C4[4];
    unsigned char size;             /* 0x1C8 */
} Level06Box;

typedef struct Moby {
    char pad_00[0x20];
    VEC3 up;                        /* 0x20 */
    char pad_2C[4];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[4];
    MobyType *type;                 /* 0x40 */
    char pad_44[0x14];
    Level06Box *box;                /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

typedef struct PLAYER PLAYER;

extern PLAYER *g_pActivePlayer;
extern const float D_L16_002B95D0[];
extern const float D_L16_002B95E0[];
extern const unsigned int D_L16_002B9610[];
extern const float D_L16_002B9620[];

extern float sqrtf(float x);
extern int MOBYCOLL_FindMobysInAABB__FPP4MobyiPC4VEC3T2iii(Moby **results, int max, const VEC3 *center,
    const VEC3 *extents, int include, int exclude, int layers);
extern int ENEMYSTATS_DamageMoby__FP4MobyUiUiP4VEC3T3T0(Moby *moby, unsigned int source,
    unsigned int damage, VEC3 *direction, VEC3 *position, Moby *attacker);
extern void PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(PLAYER *player, const MATRIX4 *matrix);
extern void AmoeboidSmall_Explode__FP4Moby(Moby *moby);
extern void Amoeboid_Explode__FP4Moby(Moby *moby);
extern void BoltThief_DestroyMoby__FP4Mobyb(Moby *moby, int a);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int a, int b, int c);

static __inline__ void VecSet(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void VecCopy(VEC3 *out, const VEC3 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static __inline__ void VecAdd(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void VecSub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void VecNegate(VEC3 *out, const VEC3 *a)
{
    out->x = -a->x;
    out->y = -a->y;
    out->z = -a->z;
}

static __inline__ void VecScale(VEC3 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ float Normalize(VEC3 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float scale;

    if (lengthSq < 9.5367431640625e-7f) {
        return 0.0f;
    }
    length = sqrtf(lengthSq);
    scale = 1.0f / length;
    VecScale(v, scale);
    return length;
}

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

/* A byte-sized truth value, like the C++ bool. */
typedef struct Bool8 {
    unsigned char value;
} Bool8;

/* True when the damage went through; 0 and -1 both mean that it did not. */
static __inline__ unsigned char WasHurt(int result)
{
    Bool8 hurt;

    hurt.value = 0;
    if (result != 0) {
        hurt.value = result != -1;
    }
    return hurt.value;
}

void Level06Box_HandleFallDamage__FP4Moby(Moby *self)
{
    Level06Box *box = self->box;
    VEC3 center;
    VEC3 extents;
    Moby *mobys[24];
    int count;
    int i;

    VecCopy(&center, &self->pos);
    center.y += D_L16_002B95E0[box->size];
    VecAdd(&center, &center, &box->velocity);
    VecSet(&extents, D_L16_002B95D0[box->size], D_L16_002B95E0[box->size], D_L16_002B95D0[box->size]);
    count = MOBYCOLL_FindMobysInAABB__FPP4MobyiPC4VEC3T2iii(mobys, 24, &center, &extents, 9, 1, 0xFFFF);
    if (count <= 0) {
        return;
    }
    for (i = 0; i < count; i++) {
        if (mobys[i] != self && !(mobys[i]->pos.y > self->pos.y) && mobys[i]->type->unk_20 != 0) {
            VEC3 direction;
            int result;

            VecSub(&direction, &mobys[i]->pos, &self->pos);
            if (Normalize(&direction) < 0.0009765625f) {
                VecNegate(&direction, &mobys[i]->up);
            }
            result = ENEMYSTATS_DamageMoby__FP4MobyUiUiP4VEC3T3T0(mobys[i], 0x1BC76FC1, D_L16_002B9610[box->size],
                                                                  &direction, &self->pos, self);
            if (mobys[i]->type->id == 0x9B5CFBD6) {
                MATRIX4 matrix;
                float push;

                CopyMatrix(&matrix, (const MATRIX4 *)mobys[i]);
                push = D_L16_002B9620[box->size];
                matrix.row[3].x += direction.x * push;
                matrix.row[3].z += direction.z * push;
                PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(g_pActivePlayer, &matrix);
            } else if (WasHurt(result)) {
                mobys[i]->flags |= 8;
                if (mobys[i]->type->id == 0xFD30C5D1) {
                    AmoeboidSmall_Explode__FP4Moby(mobys[i]);
                } else if (mobys[i]->type->id == 0xD1054DAD) {
                    Amoeboid_Explode__FP4Moby(mobys[i]);
                } else if (mobys[i]->type->id == 0x0CAD4AF1) {
                    BoltThief_DestroyMoby__FP4Mobyb(mobys[i], 1);
                } else {
                    MOBY_DestroyMoby__FP4MobybN21(mobys[i], 1, 1, 1);
                }
            }
        }
    }
}
