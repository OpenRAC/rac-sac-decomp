/* MOBYCOLL_FindMobyWithSphere__FPC4VEC3fiii25MobyFormCollisionCategoryUi -- 468 bytes. LEVEL1.REL 0x0296B8 (30 placements).
 *
 * Not a match. Profile divpad:-O2 -G0.
 * First difference: body byte 0x74; 2 of 117 words differ.
 * Stack layout only. With the alternative divide-padding profile, the code
 * matches except that the spilled mask argument is stored one word lower
 * than in retail, with its reloads following suit. This hints that retail
 * has one more stack object or spilled temporary in the frame.
 *
 * Gathers the dynamic grid entries overlapping a box around a sphere, then
 * returns the first moby whose layer and form filters pass and whose
 * collision data (primitives or mesh) actually touches the sphere. It
 * returns 0 if none does.
 *
 * Reopen with an additional local whose address or lifetime reserves one
 * more word in the frame, such as a result struct, or with the gather
 * helper not inlined, since retail probably has a call-site temporary that
 * the attempt lacks.
 */
typedef struct { float x, y, z; } Vec3;

typedef struct {
    Vec3 lo;
    float pad_0C;
    Vec3 hi;
    float pad_1C;
} Query;

typedef struct {
    unsigned char kind;
    char pad_01[3];
    int w04;
} Prof;

typedef struct {
    char pad_00[0xC];
    Prof *profs[1];
} Slot;

typedef struct {
    char pad_00[4];
    Slot *slots;
    char pad_08[0x43];
    unsigned char layer;
} Info;

typedef struct {
    char pad_00[0x40];
    Info *info;
    unsigned char slot;
    char pad_45[0x36];
    unsigned char form;
} Ent;

typedef struct {
    int w00;
    Ent *ent;
} Ref;

typedef struct {
    char pad_00[0x68];
} Cell;

extern Cell G_dynaGrid[2];
extern Ref **g_dynaGridResults;
extern int WORLDGRID_IntersectBox__FPPC24WorldGridIntersectResultPC9WorldGridPC4VEC3T2ii(Ref **list, Cell *cell, Vec3 *lo, Vec3 *hi, int a, int b);
extern int MOBYCOLL_TestSphereWithPrims__FPC4VEC3fPC12MobyCollPrimiPC7MATRIX4(Vec3 *pos, float r, int a, int b, Ent *e);
extern int COL_TestSphereWithMesh__FPC4VEC3fPC13CollisionMeshPC7MATRIX4(Vec3 *pos, float r, int a, Ent *e);

static __inline__ Ref **Gather(Vec3 *lo, Vec3 *hi, int a, int b)
{
    Ref **list = g_dynaGridResults;
    Cell *cell = G_dynaGrid;

    do {
        list += WORLDGRID_IntersectBox__FPPC24WorldGridIntersectResultPC9WorldGridPC4VEC3T2ii(list, cell, lo, hi, a, b);
        cell++;
    } while (cell < G_dynaGrid + 2);
    return list;
}

Ent *MOBYCOLL_FindMobyWithSphere__FPC4VEC3fiii25MobyFormCollisionCategoryUi(Vec3 *pos, float r, int a, int b, int mask, int index, unsigned int formMask)
{
    Query q;
    Ref **list;
    Ref **base;
    Ref **end;
    Ref **p;
    Ent *e;
    Info *info;
    Slot *s;
    Prof *prof;
    int hit;
    int n;
    unsigned int bit;

    q.lo.x = pos->x - r;
    q.lo.y = pos->y - r;
    q.lo.z = pos->z - r;
    q.hi.x = pos->x + r;
    q.hi.y = pos->y + r;
    q.hi.z = pos->z + r;
    list = Gather(&q.lo, &q.hi, a, b);
    base = g_dynaGridResults;
    n = list - base;
    p = base;
    end = base + n;
    for (; p != end; p++) {
        e = (*p)->ent;
        info = e->info;
        if (((mask >> info->layer) ^ 1) & 1) {
            continue;
        }
        if (e->form != 0) {
            bit = 1 << e->form;
            if ((formMask & bit) == 0) {
                continue;
            }
        }
        s = (Slot *)((char *)info->slots + e->slot * 0x34);
        prof = s->profs[index];
        if (prof != 0) {
            hit = MOBYCOLL_TestSphereWithPrims__FPC4VEC3fPC12MobyCollPrimiPC7MATRIX4(pos, r, prof->w04, prof->kind, e);
        } else {
            hit = COL_TestSphereWithMesh__FPC4VEC3fPC13CollisionMeshPC7MATRIX4(pos, r, *(int *)((char *)s + 0x14), e);
        }
        if (hit != 0) {
            return e;
        }
    }
    return 0;
}
