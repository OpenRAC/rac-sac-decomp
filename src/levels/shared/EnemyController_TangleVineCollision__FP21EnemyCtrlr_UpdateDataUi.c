/* EnemyController_TangleVineCollision__FP21EnemyCtrlr_UpdateDataUi -- 676 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Pushes the enemies of the controller out of every tangle vine blossom that
 * can be collided with, as far as their navigation allows. The two moved
 * coordinates are copied first and then overwritten, and both branches repeat
 * the code that checks and stores the new position, as in the original code.
 */

typedef struct VEC2 { float x, y; } VEC2;
typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos;                       /* 0x30 */
    char pad_40[0x24];
    unsigned int flags;             /* 0x64 */
    char pad_68[0x18];
} Moby;

typedef struct EnemyControllerEntry {
    Moby *moby;                     /* 0x00 */
    void *navigate;                 /* 0x04 */
    char pad_08[8];
    float radius;                   /* 0x10 */
} EnemyControllerEntry;

typedef struct EnemyCtrlr_UpdateData {
    EnemyControllerEntry *entry;    /* 0x00 */
    char pad_04[0x1C];
} EnemyCtrlr_UpdateData;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;                    /* 0x0C */
    char pad_10[0x2C];
    int numMobys;                   /* 0x3C */
} MobyType;

extern MobyType *D_L01_0026B700;
extern VEC3 G_AtVector;

extern float sqrtf(float x);
extern int TangleVineBlossom_IsCollidable__FP4Moby(Moby *moby);
extern int Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(const void *navigate, VEC4 *pos, unsigned char *moved, unsigned int flags);
extern void MOBY_Moved__FP4Moby(Moby *moby);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Copy(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

/* The horizontal offset from b to a; returns its squared length. */
static __inline__ float FlatOffset(VEC2 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->z - b->z;
    return out->x * out->x + out->y * out->y;
}

static __inline__ void AddFlat(VEC4 *pos, float x, float z, float amount)
{
    pos->x += x * amount;
    pos->z += z * amount;
}

void EnemyController_TangleVineCollision__FP21EnemyCtrlr_UpdateDataUi(EnemyCtrlr_UpdateData *data, unsigned int count)
{
    Moby *vine = D_L01_0026B700->mobys;
    Moby *end = vine + D_L01_0026B700->numMobys;

    for (; vine != end; vine++) {
        if ((vine->flags & 1) && TangleVineBlossom_IsCollidable__FP4Moby(vine)) {
            unsigned int i;

            for (i = 0; i < count; i++) {
                EnemyControllerEntry *entry = data[i].entry;
                Moby *moby = entry->moby;
                float radius = entry->radius + 0.4f;
                VEC2 delta;
                float square = FlatOffset(&delta, &moby->pos, &vine->pos);
                VEC4 pos;
                float dist;
                float depth;

                if (square >= radius * radius)
                    continue;
                dist = Sqrt(square);
                depth = radius - dist;
                if (dist > 0.00001f) {
                    float scale = depth / dist;

                    Copy(&pos, &moby->pos);
                    AddFlat(&pos, delta.x, delta.y, scale);
                    if (Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(entry->navigate, &pos, 0, 0)) {
                        Copy(&moby->pos, &pos);
                        MOBY_Moved__FP4Moby(entry->moby);
                    }
                } else {
                    Copy(&pos, &moby->pos);
                    AddFlat(&pos, G_AtVector.x, G_AtVector.z, depth);
                    if (Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(entry->navigate, &pos, 0, 0)) {
                        Copy(&moby->pos, &pos);
                        MOBY_Moved__FP4Moby(entry->moby);
                    }
                }
            }
        }
    }
}
