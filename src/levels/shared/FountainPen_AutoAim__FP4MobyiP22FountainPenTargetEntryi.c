/* FountainPen_AutoAim__FP4MobyiP22FountainPenTargetEntryi -- 624 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Collects the mobys of one target type that the pen can aim at: alive, accepted by the
 * target type, close enough and roughly in the player's aiming direction. Returns how
 * many it wrote to the list.
 *
 * Whether the target type has its test at all is checked before the loop, but the answer is
 * never read. The compiler removes the check, and the retail code shows it only in the
 * registers of the counter and of the list.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 row[4]; } MATRIX4;
typedef struct PLAYER PLAYER;

typedef struct FountainPenState {
    PLAYER *player;                         /* 0x00 */
} FountainPenState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[0x1C];
    FountainPenState *state;                /* 0x58 */
    char pad_5C[8];
    int flags;                              /* 0x64 */
    char pad_68[0x18];
} Moby;

typedef struct MobyPool {
    char pad_00[0xC];
    Moby *mobys;                            /* 0x0C */
    char pad_10[0x2C];
    int numMobys;                           /* 0x3C */
} MobyPool;

typedef struct FountainPenTargetVTable {
    int (*isTarget)(const Moby *moby);      /* 0x00 */
    void *hit;                              /* 0x04 */
    void *getPos;                           /* 0x08 */
} FountainPenTargetVTable;

typedef struct FountainPenTargetEntry {
    Moby *moby;                             /* 0x00 */
    float alignment;                        /* 0x04 */
} FountainPenTargetEntry;

extern MobyPool *D_L01_003B1D48[];
extern const FountainPenTargetVTable D_L01_002ABFC0[];
extern const MATRIX4 *PLAYER_GetAimMatrix__FP6PLAYER(PLAYER *player);
extern float sqrtf(float x);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

/* Makes a vector one unit long and returns the length it had. */
static __inline__ float Normalize(VEC3 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float scale;

    if (lengthSq < 9.53674316e-07f)
        return 0.0f;
    length = Sqrt(lengthSq);
    scale = 1.0f / length;
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
    return length;
}

int FountainPen_AutoAim__FP4MobyiP22FountainPenTargetEntryi(Moby *self, int targetType, FountainPenTargetEntry *entry,
    int maxEntries)
{
    const FountainPenTargetVTable *vtable;
    const MATRIX4 *aim;
    MobyPool *pool;
    Moby *moby;
    Moby *end;
    int count;
    int missing;

    if (maxEntries == 0)
        return 0;
    pool = D_L01_003B1D48[targetType];
    if (pool == 0)
        return 0;
    count = 0;
    vtable = &D_L01_002ABFC0[targetType];
    aim = PLAYER_GetAimMatrix__FP6PLAYER(self->state->player);
    moby = pool->mobys;
    end = moby + pool->numMobys;
    missing = vtable == 0 || vtable->isTarget == 0;
    for (; moby != end; moby++) {
        VEC3 delta;
        float alignment;

        if ((moby->flags & 7) != 1)
            continue;
        if (!vtable->isTarget(moby))
            continue;
        Subtract(&delta, &moby->pos, &self->pos);
        if (Normalize(&delta) > 10.0f)
            continue;
        alignment = Dot(&delta, (const VEC3 *)&aim->row[2]);
        if (alignment >= 0.70710677f) {
            entry->alignment = alignment;
            entry->moby = moby;
            entry++;
            count++;
            if (count >= maxEntries)
                break;
        }
    }
    return count;
}
