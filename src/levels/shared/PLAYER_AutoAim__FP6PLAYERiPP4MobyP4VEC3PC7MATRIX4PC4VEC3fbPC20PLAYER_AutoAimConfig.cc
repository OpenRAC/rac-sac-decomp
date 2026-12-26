/* PLAYER_AutoAim__FP6PLAYERiPP4MobyP4VEC3PC7MATRIX4PC4VEC3fbPC20PLAYER_AutoAimConfig -- 2424 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fills the list of targets a weapon may aim at by itself, best target first, and returns their number;
 * the direction to the first one is written out as well. The grid is asked for everything in a cone or a
 * pyramid in front of the player. A moby is kept when its category may be aimed at, it is in front, within
 * range, in sight if asked, and close enough to the aiming direction. Its score is the angle and the
 * distance, and the lowest score comes first. A moby of category 1 drives all others out of the list, and
 * when the configuration asks for it nothing else is kept while such a moby is in range. Of two targets with
 * nearly the same score the lower one comes first; the configuration can ask for that at any score. The form
 * is marked as busy while the list is made.
 *
 * The retail frame holds three vectors in the loop and two in the last block that no instruction uses;
 * they are declared here as `unread`. The list of the first search has room for 20 mobys although 16 is
 * passed to the search: only the retail frame shows that it is larger than that, not its exact length.
 * As in the retail code, the size of the pyramid is built in a cleared temporary and copied twice, and the
 * vectors from the player and from the aiming point to a moby are stored on the stack and never read back.
 */

typedef struct VEC3 { union { struct { float x, y, z; }; float m[3]; }; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 right, up, forward, pos; } MATRIX4;

typedef struct MobyClass {
    char pad_00[0x4B];
    unsigned char category;                 /* 0x4B */
} MobyClass;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[4];
    MobyClass *moClass;                     /* 0x40 */
    char pad_44[0x20];
    int flags;                              /* 0x64 */
} Moby;

typedef struct MobyForm {
    char pad_00[0xC];
    unsigned short flags;                   /* 0x0C */
} MobyForm;

typedef struct PLAYER {
    char pad_000[0x264];
    unsigned int flags;                     /* 0x264 */
    char pad_268[0xA94 - 0x268];
    MobyForm form;                          /* 0xA94 */
} PLAYER;

typedef struct PLAYER_AutoAimConfig {
    float width;                            /* 0x00 */
    float minCos;                           /* 0x04 */
    float coneSlope;                        /* 0x08 */
    float minCos3D;                         /* 0x0C */
    float backOff;                          /* 0x10 */
    unsigned char always;                   /* 0x14 */
    unsigned char preferLower;              /* 0x15 */
    unsigned char needSight;                /* 0x16 */
    unsigned char preferredOnly;            /* 0x17 */
    unsigned char useCone;                  /* 0x18 */
    unsigned char allyTargets;              /* 0x19 */
} PLAYER_AutoAimConfig;

typedef struct LineSegment {
    VEC3 from, to, delta;
} LineSegment;

typedef struct GridEntry {
    int unk_00;
    Moby *moby;                             /* 0x04 */
} GridEntry;

typedef struct WorldGrid { char pad_00[0x68]; } WorldGrid;
extern "C" WorldGrid G_dynaGrid[2];
extern "C" GridEntry **g_dynaGridResults;
extern "C" float D_L01_003B5E40[];
extern "C" unsigned char D_L01_003B5E80[];
extern "C" float sqrtf(float);
extern "C" float acosf(float);
extern "C" int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(Moby **out, int max, const VEC3 *pos, float range, int include, int exclude, int categories, int category);
extern "C" void GetAABBFromCone__FP4VEC3T0PC4VEC3T2ff(VEC3 *lo, VEC3 *hi, const VEC3 *start, const VEC3 *direction, float length, float radius);
extern "C" void GetAABBFromPyramid__FP4VEC3T0PC4VEC3N42(VEC3 *lo, VEC3 *hi, const VEC3 *start, const VEC3 *size, const VEC3 *right, const VEC3 *up, const VEC3 *forward);
extern "C" int WORLDGRID_IntersectBox__FPPC24WorldGridIntersectResultPC9WorldGridPC4VEC3T2ii(GridEntry **results, const WorldGrid *grid, const VEC3 *lo, const VEC3 *hi, int include, int exclude);
extern "C" void MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(const Moby *moby, VEC3 *out, int predict, int useBone);
extern "C" int COL_FindFirstIntersectingTri__FRC11LineSegmentPf(const LineSegment *segment, float *t);
extern "C" void func_L01_17DD18(Moby *moby, int preferred, int index, Moby **out, int max, float score);

#define FORWARD(m) ((const VEC3 *)&(m)->forward)

static __inline__ const int *Min(const int *a, const int *b)
{
    return *a < *b ? a : b;
}

static __inline__ void ScaleAdd(VEC3 *out, const VEC3 *a, const VEC3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float LengthSquaredXZ(const VEC3 *a)
{
    return a->x * a->x + a->z * a->z;
}

static __inline__ VEC3 GetPyramidSize(const PLAYER_AutoAimConfig *config, float range)
{
    VEC3 size = { config->width * range, range * 0.7f, range };

    return size;
}

static __inline__ int QueryGrids(const VEC3 *lo, const VEC3 *hi, int include)
{
    GridEntry **out = g_dynaGridResults;
    const WorldGrid *grid = G_dynaGrid;

    do {
        out += WORLDGRID_IntersectBox__FPPC24WorldGridIntersectResultPC9WorldGridPC4VEC3T2ii(out, grid, lo, hi, include, 1);
        grid++;
    } while (grid < G_dynaGrid + 2);
    return out - g_dynaGridResults;
}

static __inline__ int IsNear(float a, float b, float range)
{
    return __builtin_fabsf(a - b) <= range;
}

static __inline__ int IsCategoryIgnored(int mask, int category)
{
    return (mask & (1 << category)) == 0;
}

static __inline__ int HasMobyInRange(const VEC3 *pos, float range)
{
    Moby *mobys[20];

    return MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(mobys, 16, pos, range, 0x529, 0x101, 2, 1) != 0;
}

static __inline__ void ClearTargets(Moby **targets, int first, int max)
{
    int i;

    for (i = first; i < max; i++)
        targets[i] = 0;
}

/* Leaves the output alone when the vector is too short. */
static __inline__ void Normalize(VEC3 *out, const VEC3 *v)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float len, inv;

    if (len2 < 9.5367431640625e-07f)
        return;
    len = sqrtf(len2);
    inv = 1.0f / len;
    out->x = inv * v->x;
    out->y = inv * v->y;
    out->z = inv * v->z;
}

static __inline__ void HoldForm(MobyForm *form)
{
    form->flags |= 8;
}

static __inline__ void ReleaseForm(MobyForm *form)
{
    form->flags &= ~8;
}

extern "C" int PLAYER_AutoAim__FP6PLAYERiPP4MobyP4VEC3PC7MATRIX4PC4VEC3fbPC20PLAYER_AutoAimConfig(PLAYER *self, int max, Moby **targets,
    VEC3 *direction, const MATRIX4 *matrix, const VEC3 *start, float range, int aim3D, const PLAYER_AutoAimConfig *config)
{
    VEC3 pos;
    int i;
    int limit;
    int found;
    unsigned int flags;
    int mask;
    float minCos;
    float range2;
    GridEntry **entry;
    GridEntry **end;
    int count;

    ClearTargets(targets, 0, max);
    limit = 16;
    max = *Min(&max, &limit);
    flags = self->flags;
    if (!(flags & 0x20) && !config->always)
        return 0;
    if (flags & 0x40000000)
        return 0;
    HoldForm(&self->form);
    minCos = aim3D ? config->minCos3D : config->minCos;
    range += config->backOff;
    ScaleAdd(&pos, (const VEC3 *)&matrix->pos, FORWARD(matrix), -config->backOff);
    range2 = range * range;
    found = 0;
    if (config->preferredOnly) {
        found = HasMobyInRange(start, range + 1.0f);
    }

    VEC3 lo, hi;

    if (aim3D || config->useCone) {
        GetAABBFromCone__FP4VEC3T0PC4VEC3T2ff(&lo, &hi, &pos, FORWARD(matrix), range, config->coneSlope * range);
    } else {
        VEC3 size = GetPyramidSize(config, range);

        GetAABBFromPyramid__FP4VEC3T0PC4VEC3N42(&lo, &hi, &pos, &size, (const VEC3 *)&matrix->right, (const VEC3 *)&matrix->up, FORWARD(matrix));
    }
    count = QueryGrids(&lo, &hi, 0x429);
    mask = config->allyTargets ? 0x226 : 0x26;
    entry = g_dynaGridResults;
    end = entry + count;
    for (; entry != end; entry++) {
        Moby *moby = (*entry)->moby;
        MobyClass *moClass;
        VEC3 offset;
        VEC3 unread1, unread2, unread3;
        float distance2, cosine, score;
        int preferred;

        if (moby->flags & 0x408)
            continue;
        moClass = moby->moClass;
        if (IsCategoryIgnored(mask, moClass->category))
            continue;
        Sub(&offset, &moby->pos, (const VEC3 *)&matrix->pos);
        if (Dot(FORWARD(matrix), &offset) < 0.0f)
            continue;
        distance2 = offset.x * offset.x + offset.z * offset.z;
        if (distance2 > range2)
            continue;
        if (distance2 < 0.01f)
            continue;
        if (config->needSight) {
            LineSegment line;
            float t;

            MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(moby, &line.from, 0, 0);
            Copy(&line.to, start);
            Sub(&line.delta, &line.to, &line.from);
            if (COL_FindFirstIntersectingTri__FRC11LineSegmentPf(&line, &t) != -1)
                continue;
        }
        {
            VEC3 delta;

            Sub(&delta, &moby->pos, &pos);
            if (aim3D) {
                float dot = Dot(FORWARD(matrix), &delta);
                float length2;

                if (dot < 0.0f)
                    continue;
                length2 = Dot(&delta, &delta);
                if (length2 < 0.0001f)
                    continue;
                cosine = dot / sqrtf(length2);
            } else {
                float dot = matrix->forward.x * delta.x + matrix->forward.z * delta.z;
                float length2, forward2;

                if (dot < 0.0f)
                    continue;
                length2 = delta.x * delta.x + delta.z * delta.z;
                if (length2 < 0.0001f)
                    continue;
                forward2 = LengthSquaredXZ(FORWARD(matrix));
                if (forward2 < 0.0001f)
                    continue;
                cosine = dot / (sqrtf(length2) * sqrtf(forward2));
            }
        }
        if (cosine < minCos)
            continue;
        preferred = moClass->category == 1;
        if (config->preferredOnly && !preferred && found)
            continue;
        if (cosine > 1.0f)
            cosine = 1.0f;
        {
            float angle = acosf(cosine);
            float distance = sqrtf(distance2);

            score = __builtin_fabsf(angle) * 57.29578f + distance * 1.75f;
        }
        for (i = 0; i < max; i++) {
            if (targets[i] == 0) {
                targets[i] = moby;
                D_L01_003B5E80[i] = preferred;
                D_L01_003B5E40[i] = score;
                goto next;
            }
            if (D_L01_003B5E80[i]) {
                if (!preferred)
                    goto next;
            } else if (preferred) {
                targets[i] = moby;
                D_L01_003B5E80[i] = preferred;
                D_L01_003B5E40[i] = score;
                ClearTargets(targets, i + 1, max);
                goto next;
            }
            Moby *other;
            do {
                other = targets[i];
            } while (0);
            if (moby->pos.y < other->pos.y && ((unsigned char)IsNear(score, D_L01_003B5E40[i], 0.01f) || config->preferLower)) {
                func_L01_17DD18(moby, preferred, i, targets, max, score);
                goto next;
            }
            if (score < D_L01_003B5E40[i]) {
                func_L01_17DD18(moby, preferred, i, targets, max, score);
                goto next;
            }
        }
next:;
    }
    ReleaseForm(&self->form);
    if (targets[0]) {
        VEC3 unread1, unread2;
        VEC3 to;
        int count;

        MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(targets[0], &to, 0, 0);
        Sub(&to, &to, start);
        Normalize(direction, &to);
        for (count = 1; count < max; count++) {
            if (targets[count] == 0)
                return count;
        }
        return max;
    }
    return 0;
}
