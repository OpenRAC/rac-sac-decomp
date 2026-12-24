/* FountainPen_UpdateTarget__FP4Moby -- 580 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Collects the possible targets of all types, sorts them by how well they are
 * aimed at, and locks the reticle on the first one in plain sight. Returns that
 * target, or 0.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                           /* 0x30 */
    char pad_3C[0x1C];
    void *state;                        /* 0x58 */
} Moby;

typedef struct Reticle {
    char pad_00[0x28];
} Reticle;

typedef struct FountainPenState {
    struct PLAYER *player;              /* 0x00 */
    Reticle reticle;                    /* 0x04 */
    unsigned char fire;                 /* 0x2C */
} FountainPenState;

typedef struct FountainPenTargetEntry {
    Moby *moby;                         /* 0x00 */
    float alignment;                    /* 0x04 */
} FountainPenTargetEntry;

typedef struct LineSegment {
    VEC3 start;                         /* 0x00 */
    VEC3 end;                           /* 0x0C */
    VEC3 delta;                         /* 0x18 */
    char pad_24[0xC];
    VEC3 dir;                           /* 0x30 */
    float pad_3C;
} LineSegment;

#define MAX_TARGETS 64
#define TARGET_TYPES 6

extern int FountainPen_AutoAim__FP4MobyiP22FountainPenTargetEntryi(Moby *self, int targetType,
    FountainPenTargetEntry *entry, int maxEntries);
extern void __introsort_loop__H4ZP22FountainPenTargetEntryZ22FountainPenTargetEntryZiZ42FountainPenTargetEntry_SortEntryComparator_X01X01PX11X21X31_v(
    FountainPenTargetEntry *first, FountainPenTargetEntry *last, FountainPenTargetEntry *type, int depth, int comp);
extern void __final_insertion_sort__H2ZP22FountainPenTargetEntryZ42FountainPenTargetEntry_SortEntryComparator_X01X01X11_v(
    FountainPenTargetEntry *first, FountainPenTargetEntry *last, int comp);
extern int COL_FindFirstIntersectingTri__FRC11LineSegmentPf(const LineSegment *line, float *t);
extern void Reticle_LockOn__FP7ReticlebPv17ReticleLockOnType(Reticle *reticle, int enabled, void *target, int type);
extern void Reticle_RenderScreen__FP7ReticlePC4VEC3if(Reticle *reticle, const VEC3 *pos, int size, float scale);
extern float sqrtf(float x);

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float s)
{
    out->x = s * v->x;
    out->y = s * v->y;
    out->z = s * v->z;
}

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void SetEnd(LineSegment *line, const VEC3 *end)
{
    float inv;

    Copy(&line->end, end);
    Sub(&line->delta, &line->end, &line->start);
    inv = 1.0f / Length(&line->delta);
    Scale(&line->dir, &line->delta, inv);
}

/* Integer base 2 logarithm. */
static __inline__ int Log2(int n)
{
    int k;

    for (k = 0; n != 1; n >>= 1) {
        k++;
    }
    return k;
}

static __inline__ void Sort(FountainPenTargetEntry *first, FountainPenTargetEntry *last)
{
    if (first != last) {
        __introsort_loop__H4ZP22FountainPenTargetEntryZ22FountainPenTargetEntryZiZ42FountainPenTargetEntry_SortEntryComparator_X01X01PX11X21X31_v(
            first, last, 0, Log2(last - first) * 2, 0);
        __final_insertion_sort__H2ZP22FountainPenTargetEntryZ42FountainPenTargetEntry_SortEntryComparator_X01X01X11_v(
            first, last, 0);
    }
}

Moby *FountainPen_UpdateTarget__FP4Moby(Moby *self)
{
    FountainPenTargetEntry entries[MAX_TARGETS];
    FountainPenState *state = self->state;
    FountainPenTargetEntry *end = entries;
    FountainPenTargetEntry *limit = &entries[MAX_TARGETS];
    Moby *target;
    int count = 0;
    int type;

    for (type = 0; type < TARGET_TYPES; type++) {
        count += FountainPen_AutoAim__FP4MobyiP22FountainPenTargetEntryi(self, type, end, limit - end);
        end = &entries[count];
    }
    target = 0;
    if (count > 0) {
        LineSegment line;
        float t;
        int i;

        Copy(&line.start, &self->pos);
        Sort(entries, end);
        for (i = 0; i < count; i++) {
            SetEnd(&line, &entries[i].moby->pos);
            if (COL_FindFirstIntersectingTri__FRC11LineSegmentPf(&line, &t) == -1) {
                target = entries[i].moby;
                break;
            }
        }
    }
    if (target != 0) {
        Reticle_LockOn__FP7ReticlebPv17ReticleLockOnType(&state->reticle, 1, target, 1);
        Reticle_RenderScreen__FP7ReticlePC4VEC3if(&state->reticle, &target->pos, 500, 1.0f);
    }
    return target;
}
