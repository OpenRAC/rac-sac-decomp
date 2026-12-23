/* MOBYCOLL_FindMobyWithDownRay__FPC4VEC3fiii25MobyFormCollisionCategory
 * -- 408 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the first object in reach of a point whose class mask matches and
 * whose class hook accepts it.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/01_pokitaru/LEVEL_01_01CB70.c.
 */

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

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

typedef struct Obj {
    char pad00[0x40];
    Cls *cls;
    unsigned char slot;
} Obj;

typedef struct Node {
    int pad;
    Obj *obj;
} Node;

extern char G_dynaGrid[];
extern Node **g_dynaGridResults;

extern int WORLDGRID_IntersectBox__FPPC24WorldGridIntersectResultPC9WorldGridPC4VEC3T2ii(Node **list, char *rec, Vec4 *pos, Vec3 *center, int a, int b);
extern int MOBYCOLL_TestDownRayWithPrims__FPC4VEC3fPC12MobyCollPrimiPC7MATRIX4(Vec3 *center, float f, int arg, int kind, Obj *o);
extern int COL_TestDownRayWithMesh__FPC4VEC3fPC13CollisionMeshPC7MATRIX4(float f, Vec3 *center, int arg, Obj *o);

Obj *MOBYCOLL_FindMobyWithDownRay__FPC4VEC3fiii25MobyFormCollisionCategory(float dy, Vec3 *center, int a, int b, int mask, int hook)
{
    Vec4 pos[2];
    Vec4 *pp;
    char *rec;
    Node **cursor;
    Node **p;
    Node **end;
    Obj *o;
    Ent *ent;
    Hook *h;
    int hit;
    int n;

    pos[0].x = center->x;
    pos[0].y = center->y - dy;
    pos[0].z = center->z;
    pp = pos;
    cursor = g_dynaGridResults;
    rec = G_dynaGrid;
    do {
        cursor += WORLDGRID_IntersectBox__FPPC24WorldGridIntersectResultPC9WorldGridPC4VEC3T2ii(cursor, rec, pp, center, a, b);
        rec += 0x68;
    } while (rec < G_dynaGrid + 0xD0);
    n = cursor - g_dynaGridResults;
    p = g_dynaGridResults;
    end = p + n;
    for (; p != end; p++) {
        o = (*p)->obj;
        if (((mask >> o->cls->group) ^ 1) & 1) {
            continue;
        }
        ent = (Ent *)((char *)o->cls->ents + o->slot * 0x34);
        h = ent->hook[hook];
        if (h != 0) {
            hit = MOBYCOLL_TestDownRayWithPrims__FPC4VEC3fPC12MobyCollPrimiPC7MATRIX4(center, dy, h->arg, h->kind, o);
        } else {
            hit = COL_TestDownRayWithMesh__FPC4VEC3fPC13CollisionMeshPC7MATRIX4(dy, center, ent->fallback, o);
        }
        if (hit != 0) {
            return o;
        }
    }
    return 0;
}
