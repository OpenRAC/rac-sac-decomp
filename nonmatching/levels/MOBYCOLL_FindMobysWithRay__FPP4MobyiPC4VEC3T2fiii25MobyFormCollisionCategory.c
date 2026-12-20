/* MOBYCOLL_FindMobysWithRay__FPP4MobyiPC4VEC3T2fiii25MobyFormCollisionCategory -- 424 bytes. LEVEL1.REL 0x02A260 (30 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x14; 20 of 106 words differ.
 * Instruction content is nearly the same, but the compiled prologue saves
 * the float callee-saved register earlier than retail, which shifts the
 * order of the other saved-register stores and moves. The two spilled
 * arguments for use after the grid-gathering calls sit one word lower in
 * the frame than in retail (frame-layout and prologue scheduling mismatch).
 *
 * Gathers the dynamic world-grid cells hit by a ray, then walks the mobys
 * found and stores into the caller's array those whose collision class bit
 * is set in the mask and whose collision primitives or mesh the ray hits,
 * up to a maximum count. Returns the number stored.
 *
 * Reopen by changing which values stay live across the grid-gather calls,
 * for example passing the max count and the category through one packed
 * local, so the frame reserves a different number of temporary words and
 * the two spill slots can move up one word.
 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Hook {
    unsigned char kind;
    char pad01[3];
    int arg;
} Hook;

typedef struct Ent {
    char pad00[0xC];
    Hook *hook[2];
    int fallback;
} Ent;

typedef struct Cls {
    char pad00[4];
    Ent *ents;
    char pad08[0x43];
    unsigned char group;
} Cls;

typedef struct Moby {
    char pad00[0x40];
    Cls *cls;
    unsigned char slot;
} Moby;

typedef struct Node {
    int pad;
    Moby *moby;
} Node;

extern char G_dynaGrid[];
extern Node **g_dynaGridResults;

extern int WORLDGRID_IntersectRay__FPPC24WorldGridIntersectResultPC9WorldGridPC4VEC3T2fii(Node **list, char *grid, const Vec3 *a, const Vec3 *b, float f, int i1, int i2);
extern int MOBYCOLL_TestRayWithPrims__FPC4VEC3T0fPC12MobyCollPrimiPC7MATRIX4(const Vec3 *a, const Vec3 *b, float f, int prims, int kind, Moby *m);
extern int COL_TestRayWithMesh__FPC4VEC3T0fPC13CollisionMeshPC7MATRIX4(const Vec3 *a, const Vec3 *b, float f, int mesh, Moby *m);

int MOBYCOLL_FindMobysWithRay__FPP4MobyiPC4VEC3T2fiii25MobyFormCollisionCategory(Moby **out, int max, const Vec3 *a, const Vec3 *b, float f, int i1, int i2, int mask, int cat)
{
    char *rec;
    Node **cursor;
    Node **p;
    Node **end;
    Moby *o;
    Ent *ent;
    Hook *h;
    int hit;
    int n;
    int count;

    cursor = g_dynaGridResults;
    rec = G_dynaGrid;
    do {
        cursor += WORLDGRID_IntersectRay__FPPC24WorldGridIntersectResultPC9WorldGridPC4VEC3T2fii(cursor, rec, a, b, f, i1, i2);
        rec += 0x68;
    } while (rec < G_dynaGrid + 0xD0);
    n = cursor - g_dynaGridResults;
    p = g_dynaGridResults;
    end = p + n;
    count = 0;
    for (; p != end; p++) {
        o = (*p)->moby;
        if (((mask >> o->cls->group) ^ 1) & 1) {
            continue;
        }
        ent = (Ent *)((char *)o->cls->ents + o->slot * 0x34);
        h = ent->hook[cat];
        if (h != 0) {
            hit = MOBYCOLL_TestRayWithPrims__FPC4VEC3T0fPC12MobyCollPrimiPC7MATRIX4(a, b, f, h->arg, h->kind, o);
        } else {
            hit = COL_TestRayWithMesh__FPC4VEC3T0fPC13CollisionMeshPC7MATRIX4(a, b, f, ent->fallback, o);
        }
        if (hit != 0) {
            out[count++] = o;
            if (count == max) {
                break;
            }
        }
    }
    return count;
}
