/* MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory -- 488 bytes. LEVEL1.REL 0x029890 (30 placements).
 *
 * Not a match. Profile divpad:-O2 -G0.
 * First difference: body byte 0x74; 4 of 122 words differ.
 * Everything matches except that the two spilled argument slots, holding
 * the max count and the layer mask used after the gather calls, sit one
 * word lower in the frame than in retail, so their load and store offsets
 * differ. This is a stack-slot layout mismatch: the compiled frame uses the
 * word just above the box corners for a spill, where retail leaves that
 * word free.
 *
 * Builds a bounding box around a sphere, gathers the world-grid moby
 * references that touch it, tests each moby whose layer bit is set in the
 * mask against the sphere (primitives or mesh), and stores hits into the
 * output array up to a maximum. Returns the count.
 *
 * Reopen by moving the scalar local declarations ahead of the box
 * declaration, so the spill slots fall at a different distance from the box
 * corners, which keep their retail layout.
 */
typedef struct { float x, y, z; } Vec3;

typedef struct { float x, y, z, w; } Vec4;

typedef struct {
    unsigned char count;
    char pad01[3];
    void *prims;
} Prof;

typedef struct {
    char pad00[0xC];
    Prof *profs[1];
} Slot;

typedef struct {
    char pad00[4];
    Slot *slots;
    char pad08[0x43];
    unsigned char layer;
} Info;

typedef struct {
    char pad00[0x40];
    Info *info;
    unsigned char slot;
} Moby;

typedef struct {
    int w00;
    Moby *moby;
} Ref;

typedef struct {
    char pad00[0x68];
} Cell;

extern Cell G_dynaGrid[2];
extern Ref **g_dynaGridResults;

extern int WORLDGRID_IntersectBox__FPPC24WorldGridIntersectResultPC9WorldGridPC4VEC3T2ii(Ref **list, Cell *cell, Vec3 *lo, Vec3 *hi, int a, int b);
extern int MOBYCOLL_TestSphereWithPrims__FPC4VEC3fPC12MobyCollPrimiPC7MATRIX4(Vec3 *pos, float r, void *prims, int count, Moby *m);
extern int COL_TestSphereWithMesh__FPC4VEC3fPC13CollisionMeshPC7MATRIX4(Vec3 *pos, float r, void *mesh, Moby *m);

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

int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(Moby **out, int max, Vec3 *pos, float r, int a, int b, int mask, int cat)
{
    Vec4 lo;
    Vec4 hi;
    Ref **list;
    Ref **base;
    Ref **end;
    Ref **p;
    Moby *m;
    Info *info;
    Slot *s;
    Prof *prof;
    int hit;
    int count;
    int n;

    count = 0;
    lo.x = pos->x - r;
    lo.y = pos->y - r;
    lo.z = pos->z - r;
    hi.x = pos->x + r;
    hi.y = pos->y + r;
    hi.z = pos->z + r;
    list = Gather((Vec3 *)&lo, (Vec3 *)&hi, a, b);
    base = g_dynaGridResults;
    n = list - base;
    p = base;
    end = base + n;
    for (; p != end; p++) {
        m = (*p)->moby;
        info = m->info;
        if (((mask >> info->layer) ^ 1) & 1) {
            continue;
        }
        s = (Slot *)((char *)info->slots + m->slot * 0x34);
        prof = s->profs[cat];
        if (prof != 0) {
            hit = MOBYCOLL_TestSphereWithPrims__FPC4VEC3fPC12MobyCollPrimiPC7MATRIX4(pos, r, prof->prims, prof->count, m);
        } else {
            hit = COL_TestSphereWithMesh__FPC4VEC3fPC13CollisionMeshPC7MATRIX4(pos, r, *(void **)((char *)s + 0x14), m);
        }
        if (hit != 0) {
            out[count++] = m;
            if (count == max) {
                break;
            }
        }
    }
    return count;
}
