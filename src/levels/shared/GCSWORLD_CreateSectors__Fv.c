/* GCSWORLD_CreateSectors__Fv -- 1876 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Cuts the rail of a space level into sectors and lists, for each sector, the scenery pieces that can
 * be seen from it, kind by kind. A second table gives the sector of every part of the rail.
 *
 * Note: the test for an empty list is a small function of its own. The retail code shows it only in the
 * places of the locals on the stack.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct GCS_Curve {
    struct GCS_CurvePoint *points;          /* 0x00 */
    int count;                              /* 0x04 */
    float length;                           /* 0x08 */
} GCS_Curve;

typedef struct GCS_CurveInterpolator {
    int index;                              /* 0x00 */
    float distance;                         /* 0x04 */
} GCS_CurveInterpolator;

typedef struct Tie {
    char pad_00[0x34];
    VEC3 center;                            /* 0x34 */
    float radius;                           /* 0x40 */
    char pad_44[0x1C];
    VEC3 worldPos;                          /* 0x60 */
    char pad_6C[4];
} Tie;

/* The pieces of one kind. */
typedef struct TieGroup {
    char pad_00[4];
    Tie *ties;                              /* 0x04 */
    int count;                              /* 0x08 */
    char pad_0C[0x14];
} TieGroup;

/* The pieces of one kind that a sector shows. */
typedef struct SectorGroup {
    TieGroup *group;                        /* 0x00 */
    Tie **ties;                             /* 0x04 */
    int count;                              /* 0x08 */
} SectorGroup;

typedef struct Sector {
    SectorGroup *groups;                    /* 0x00 */
    int groupCount;                         /* 0x04 */
    Tie **ties;                             /* 0x08 */
    int tieCount;                           /* 0x0C */
    int firstPart;                          /* 0x10 */
} Sector;

typedef struct GcsWorld {
    char pad_000[0xEC];
    TieGroup *groups;                       /* 0x0EC */
    int groupCount;                         /* 0x0F0 */
    char pad_0F4[0xA4];
    Sector *sectors;                        /* 0x198 */
    int sectorCount;                        /* 0x19C */
    unsigned char *sectorOfPart;            /* 0x1A0 */
} GcsWorld;

extern GcsWorld g_gcs_world;
extern GCS_Curve D_L24_0035EE7C;
extern float g_tweak_gcsworld_fadeInDist;
extern float ceilf(float x);
extern float sqrtf(float x);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void GCSUTIL_ResetCurveInterpolator__FP21GCS_CurveInterpolatori(GCS_CurveInterpolator *position, int index);
extern void GCSUTIL_MoveCurveInterpolator__FP21GCS_CurveInterpolatorPC9GCS_CurvefbT3(GCS_CurveInterpolator *position, const GCS_Curve *curve, float distance, int loop, int process);
extern void GCSUTIL_EvalCurve__FP4VEC3N20PC9GCS_CurvePC21GCS_CurveInterpolator(VEC3 *pos, VEC3 *forward, VEC3 *up, const GCS_Curve *curve, const GCS_CurveInterpolator *position);

static __inline__ void *New(unsigned int size)
{
    return size != 0 ? _Alloc__6ApeMemUi10ApeMemPooli(size, 0, 0x10) : 0;
}

/* Tells whether a piece can be seen from a place of the rail. */
static __inline__ int IsInView(const Tie *tie, const VEC3 *pos, const VEC3 *forward, float margin)
{
    float dx = tie->worldPos.x - pos->x;
    float dy = tie->worldPos.y - pos->y;
    float dz = tie->worldPos.z - pos->z;
    float cx = dx + tie->center.x;
    float cy = dy + tie->center.y;
    float cz = dz + tie->center.z;
    float radius = tie->radius + margin;
    float ahead = cx * forward->x + cy * forward->y + cz * forward->z + radius;
    float distance = sqrtf(dx * dx + dy * dy + dz * dz);

    return distance - radius < g_tweak_gcsworld_fadeInDist && ahead > 0.0f;
}

static __inline__ unsigned char IsEmpty(int count)
{
    return count == 0;
}

void GCSWORLD_CreateSectors__Fv(void)
{
    GCS_CurveInterpolator end;
    GCS_CurveInterpolator at;
    VEC3 pos;
    VEC3 forward;
    VEC3 up;
    const GCS_Curve *rail = &D_L24_0035EE7C;
    int partCount = rail->count;
    float parts = rail->length / 500.0f;
    int maxSectors = (int)ceilf(parts);
    Sector *sectors;
    Sector *sector;
    int last;
    unsigned char *table;
    int count;
    int i, k;

    sectors = New(maxSectors * sizeof(Sector));
    GCSUTIL_ResetCurveInterpolator__FP21GCS_CurveInterpolatori(&end, 0);
    sector = sectors;
    last = partCount - 2;
    do {
        int first = end.index;
        int groupTotal;
        int tieTotal;
        int groupCount;
        TieGroup *group;
        int seen;
        int tieCount;
        int j;
        int i;

        GCSUTIL_MoveCurveInterpolator__FP21GCS_CurveInterpolatorPC9GCS_CurvefbT3(&end, rail, end.distance + 500.0f, 0, 0);
        if (end.distance > 0.0f && end.index < last) {
            end.index++;
            end.distance = 0.0f;
        }

        /* First pass: count the kinds and the pieces to list. */
        groupTotal = 0;
        tieTotal = 0;
        groupCount = g_gcs_world.groupCount;
        for (i = 0; i != groupCount; i++) {
            group = &g_gcs_world.groups[i];
            seen = 0;
            tieCount = group->count;
            for (j = 0; j != tieCount; j++) {
                Tie *tie = &group->ties[j];
                int done;

                at.index = first;
                at.distance = 0.0f;
                for (;;) {
                    unsigned char inView;

                    GCSUTIL_MoveCurveInterpolator__FP21GCS_CurveInterpolatorPC9GCS_CurvefbT3(&at, rail, 100.0f, 0, 0);
                    done = 0;
                    if (at.index >= end.index) {
                        GCSUTIL_EvalCurve__FP4VEC3N20PC9GCS_CurvePC21GCS_CurveInterpolator(&pos, &forward, &up, rail, &end);
                        done = 1;
                    } else {
                        GCSUTIL_EvalCurve__FP4VEC3N20PC9GCS_CurvePC21GCS_CurveInterpolator(&pos, &forward, &up, rail, &at);
                    }
                    inView = IsInView(tie, &pos, &forward, 100.0f);
                    if (inView) {
                        seen++;
                        break;
                    }
                    if (done) {
                        break;
                    }
                }
            }
            if (seen != 0) {
                tieTotal += seen;
                groupTotal++;
            }
        }

        if (!IsEmpty(tieTotal)) {
            /* Second pass: the same search, which now fills the lists. */
            SectorGroup *groups = New(groupTotal * sizeof(SectorGroup));
            Tie **ties = New(tieTotal * sizeof(Tie *));
            SectorGroup *groupOut = groups;
            Tie **tieOut = ties;
            int i, j;
            VEC3 forward;
            VEC3 up;

            for (i = 0; i != groupCount; i++) {
                TieGroup *group = &g_gcs_world.groups[i];
                int tieCount = group->count;
                Tie **firstTie = tieOut;

                for (j = 0; j != tieCount; j++) {
                    Tie *tie = &group->ties[j];
                    int done;

                    at.index = first;
                    at.distance = 0.0f;
                    for (;;) {
                        unsigned char inView;

                        GCSUTIL_MoveCurveInterpolator__FP21GCS_CurveInterpolatorPC9GCS_CurvefbT3(&at, rail, 100.0f, 0, 0);
                        done = 0;
                        if (at.index >= end.index) {
                            GCSUTIL_EvalCurve__FP4VEC3N20PC9GCS_CurvePC21GCS_CurveInterpolator(&pos, &forward, &up, rail, &end);
                            done = 1;
                        } else {
                            GCSUTIL_EvalCurve__FP4VEC3N20PC9GCS_CurvePC21GCS_CurveInterpolator(&pos, &forward, &up, rail, &at);
                        }
                        inView = IsInView(tie, &pos, &forward, 100.0f);
                        if (inView) {
                            *tieOut++ = tie;
                            break;
                        }
                        if (done) {
                            break;
                        }
                    }
                }
                if (tieOut - firstTie != 0) {
                    groupOut->group = group;
                    groupOut->ties = firstTie;
                    groupOut->count = tieOut - firstTie;
                    groupOut++;
                }
            }
            sector->groups = groups;
            sector->ties = ties;
        } else {
            sector->groups = 0;
            sector->ties = 0;
        }
        sector->groupCount = groupTotal;
        sector->tieCount = tieTotal;
        sector->firstPart = first;
        sector++;
    } while (end.index != last);

    g_gcs_world.sectors = sectors;
    g_gcs_world.sectorCount = sector - sectors;
    count = g_gcs_world.sectorCount;

    /* The sector of every part of the rail. */
    table = New(partCount);
    k = 0;
    for (i = 1; i < count; i++) {
        int firstPart = sectors[i].firstPart;

        for (; k < firstPart; k++) {
            table[k] = i - 1;
        }
    }
    for (; k < partCount; k++) {
        table[k] = count - 1;
    }
    g_gcs_world.sectorOfPart = table;
}
