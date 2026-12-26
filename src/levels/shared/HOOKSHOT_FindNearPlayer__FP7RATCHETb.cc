/* HOOKSHOT_FindNearPlayer__FP7RATCHETb -- 1264 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds a hook for the hypershot in front of the player. Collects up to 16 hooks in the pyramid
 * in front of the aim, then checks for each one that it is in front, within its range, not straight
 * above or below, within 45 degrees of the aim, and not hidden by the world. Returns the first hook
 * that passes, or the nearest one when asked to.
 *
 * The object without data in Gather is only visible in the stack frame, where the retail code
 * keeps a slot that no instruction touches. Its name is ours, its class is not known.
 *
 * When the way to the hook is very short, the helper that normalizes a vector copies it to its
 * output, here onto itself. The compiler removes this copy; what shows it are the registers: the
 * parts of the direction stay in registers of their own beside their squares.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/24_treehouse/LEVEL_24_05F288.cc.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct MATRIX4 {
    VEC3 right;                     /* 0x00 */
    float pad_0C;
    VEC3 up;                        /* 0x10 */
    float pad_1C;
    VEC3 at;                        /* 0x20 */
    float pad_2C;
    VEC3 pos;                       /* 0x30 */
    float pad_3C;
} MATRIX4;

typedef struct MobyType {
    char pad_00[0x30];
    int name;                       /* 0x30 */
} MobyType;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[4];
    MobyType *type;                 /* 0x40 */
    char pad_44[0x20];
    unsigned int flags;             /* 0x64 */
} Moby;

typedef struct RATCHET {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
    char pad_264[0x150];
    Moby *gun;                      /* 0x3B4 */
} RATCHET;

typedef struct GridEntry {
    char pad_00[2];
    unsigned char kind;             /* 0x02 */
    char pad_03;
    Moby *moby;                     /* 0x04 */
} GridEntry;

typedef struct WorldGrid { char pad_00[0x68]; } WorldGrid;
typedef struct CollSurfaceInfo { char pad_00[0x20]; } CollSurfaceInfo;

extern "C" GridEntry **g_dynaGridResults;
extern "C" WorldGrid G_dynaGrid[2];
extern "C" const VEC3 D_L03_002D3808;
extern "C" int D_L03_003DAE40;
extern "C" float sqrtf(float x);
extern "C" const MATRIX4 *PLAYER_GetAimMatrix__FP6PLAYER(RATCHET *player);
extern "C" float Hookshot_GetRangeSq__FP4Moby(Moby *hook);
extern "C" void GetAABBFromPyramid__FP4VEC3T0PC4VEC3N42(VEC3 *min, VEC3 *max, const VEC3 *tip, const VEC3 *size,
                                                    const VEC3 *right, const VEC3 *up, const VEC3 *at);
extern "C" int WORLDGRID_IntersectBox__FPPC24WorldGridIntersectResultPC9WorldGridPC4VEC3T2ii(
    GridEntry **results, WorldGrid *grid, const VEC3 *min, const VEC3 *max, int typeFlags, int flags);
extern "C" int MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(
    float *outDistance, CollSurfaceInfo *outInfo, const VEC3 *origin, const VEC3 *dir, float length,
    int flags, int arg7, int arg8, unsigned int arg9);

static inline void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void Scale(VEC3 *out, const VEC3 *v, float scale)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

static inline float LengthSquared(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

/* Scales the vector to length one and returns the length it had; zero for a very short vector. */
static inline float Normalize(VEC3 *out, const VEC3 *v)
{
    float square = LengthSquared(v);
    float length;
    float scale;

    if (square < 1.0f / 1048576.0f) {
        Copy(out, v);
        return 0.0f;
    }
    length = sqrtf(square);
    scale = 1.0f / length;
    Scale(out, v, scale);
    return length;
}

/* An object without data: its constructor and destructor have no code. */
struct Scope {
    Scope() {}
    ~Scope() {}
};

/* Fills the result list with the entries of both grids that touch the pyramid in front of the player. */
static inline GridEntry **Gather(const MATRIX4 *aim, VEC3 *min, VEC3 *max)
{
    VEC3 size = D_L03_002D3808;
    GridEntry **out;
    WorldGrid *grid;
    Scope scope;

    GetAABBFromPyramid__FP4VEC3T0PC4VEC3N42(min, max, &aim->pos, &size, &aim->right, &aim->up, &aim->at);
    out = g_dynaGridResults;
    grid = G_dynaGrid;
    do {
        out += WORLDGRID_IntersectBox__FPPC24WorldGridIntersectResultPC9WorldGridPC4VEC3T2ii(out, grid, min, max, 0x1FFF, 0x1410);
        grid++;
    } while (grid < G_dynaGrid + 2);
    return out;
}

extern "C" Moby *HOOKSHOT_FindNearPlayer__FP7RATCHETb(RATCHET *self, int nearest)
{
    Moby *hooks[16];
    const MATRIX4 *aim;
    Moby *best;
    Moby *hook;
    float bestDistance;
    float distance;
    float forward;
    float square;
    float flat;
    float rise;
    float length;
    float lengths;
    float cosine;
    GridEntry **entry;
    GridEntry **end;
    int found;
    unsigned int count;
    unsigned int i;

    bestDistance = 0.0f;
    aim = PLAYER_GetAimMatrix__FP6PLAYER(self);
    best = 0;
    count = 0;
    {
        VEC3 min;
        VEC3 max;

        found = Gather(aim, &min, &max) - g_dynaGridResults;
    }
    entry = g_dynaGridResults;
    end = entry + found;
    for (; entry != end; entry++) {
        if (count < 16 && (*entry)->kind == 5) {
            Moby *moby = (*entry)->moby;

            if (moby->type->name == D_L03_003DAE40 && (moby->flags & 0x400) == 0)
                hooks[count++] = moby;
        }
    }
    for (i = 0; i < count; i++) {
        VEC3 delta;
        VEC3 origin;
        VEC3 direction;
        CollSurfaceInfo surface;
        float hit;

        hook = hooks[i];
        Sub(&delta, &hook->pos, &aim->pos);
        forward = aim->at.x * delta.x + aim->at.z * delta.z;
        if (forward < 0.0f)
            continue;
        square = LengthSquared(&delta);
        if (square < 0.0001f)
            continue;
        if (Hookshot_GetRangeSq__FP4Moby(hook) < square)
            continue;
        flat = delta.x * delta.x + delta.z * delta.z;
        rise = (hook->pos.y - aim->pos.y) * 0.1f;
        if (flat < rise * rise)
            continue;
        length = LengthSquared(&aim->at);
        if (length < 0.0001f)
            continue;
        lengths = sqrtf(flat) * sqrtf(length);
        cosine = forward / lengths;
        if (cosine < 0.707106f)
            continue;
        if (self->gun != 0)
            Copy(&origin, &self->gun->pos);
        else
            Copy(&origin, &self->moby->pos);
        Sub(&direction, &hook->pos, &origin);
        {
            float reach = Normalize(&direction, &direction);

            if (MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(&hit, &surface, &origin, &direction,
                    reach, 0x868, 0, 0, 0) && hit > 0.0f)
                continue;
        }
        if (!nearest)
            return hook;
        distance = sqrtf(square);
        if (best == 0 || distance < bestDistance) {
            best = hook;
            bestDistance = distance;
        }
    }
    return best;
}
