/* func_L01_117D98 -- 596 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Collects the objects below the given one and keeps the highest that has a
 * listed kind and exactly the same horizontal position. Writes its height
 * plus 1.0 and returns it, or returns 0.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/03_kalidon/LEVEL_03_1DBA28.c.
 */

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Kind {
    char pad00[0x30];
    int id;
} Kind;

typedef struct Obj {
    char pad00[0x30];
    float pos[3];
    char pad3C[4];
    Kind *kind;
    char pad44[0x20];
    unsigned int flags;
} Obj;

typedef struct Node {
    int pad;
    Obj *obj;
} Node;

typedef struct Region {
    char pad00[0x68];
} Region;

extern Region G_dynaGrid[2];
extern Node **g_dynaGridResults;
extern float D_L01_002AA260;
extern int D_L01_002AE900[5];

extern int WORLDGRID_IntersectBox__FPPC24WorldGridIntersectResultPC9WorldGridPC4VEC3T2ii(Node **list, Region *region, Vec4 *lo, float *hi, int a, int b);

Obj *func_L01_117D98(Obj *obj, float *height)
{
    Vec4 below[2];
    Vec4 *lo;
    float *pos;
    float x;
    float y;
    float z;
    float best;
    Obj *found;
    Obj *o;
    Node **cursor;
    Node **p;
    Node **end;
    Region *region;
    unsigned int k;
    int count;

    found = 0;
    best = D_L01_002AA260;
    pos = obj->pos;
    x = obj->pos[0];
    z = obj->pos[2];
    lo = below;
    below[0].x = x;
    y = obj->pos[1];
    cursor = g_dynaGridResults;
    region = G_dynaGrid;
    below[0].y = pos[1] - 20.0f;
    below[0].z = pos[2];
    do {
        cursor += WORLDGRID_IntersectBox__FPPC24WorldGridIntersectResultPC9WorldGridPC4VEC3T2ii(cursor, region, lo, pos, 0x29, 1);
        region++;
    } while (region < G_dynaGrid + 2);
    count = cursor - g_dynaGridResults;
    p = g_dynaGridResults;
    end = p + count;
    for (; p != end; p++) {
        o = (*p)->obj;
        for (k = 0; k < 5; k++) {
            if (o->kind != 0 && o->kind->id == D_L01_002AE900[k]) {
                if ((o->flags & 7) == 1 && o->pos[1] < obj->pos[1] && x == o->pos[0] && z == o->pos[2]
                    && o->pos[1] < y && best < o->pos[1]) {
                    best = o->pos[1];
                    found = o;
                }
                break;
            }
        }
    }
    if (best != D_L01_002AA260) {
        if (best + 0.01f < obj->pos[1]) {
            *height = best + 1.0f;
            return found;
        }
    }
    return 0;
}
