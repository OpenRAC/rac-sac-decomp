/* func_L01_0188C8 -- 464 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Computes the bounding box of the whole level (collision mesh bounds, or
 * +-1000 when absent), merges in every moby, tie and shrub, then grows it by
 * one unit on every side.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_012D80.c.
 */
typedef struct V3 {
    float x;
    float y;
    float z;
} V3;

typedef struct Bounds {
    char pad00[0x38];
    V3 min;
    V3 max;
} Bounds;

typedef struct Part {
    char pad00[0x80];
} Part;

typedef struct Rec2 {
    char pad00[0x62];
    unsigned char n;
} Rec2;

typedef struct Rec3 {
    char pad00[0x51];
    unsigned char n;
} Rec3;

typedef struct Level {
    char pad00[0x1C];
    Rec3 *list3;
    int cnt3;
    char pad24[0x2C - 0x24];
    Rec2 *list2;
    unsigned int cnt2;
    char pad34[0x44 - 0x34];
    Part *parts;
    int nparts;
} Level;

extern Bounds *G_pPrimaryCollisionMesh[1];
extern Level *G_UberBOG;

extern void MOBY_MergeCollisionMotionBound__FP4VEC3T0PC4Moby(float *lo, float *hi, Part *p);
extern void TIE_MergeCollisionMotionBound__FP4VEC3T0PC3Tie(float *lo, float *hi, Rec2 *r);
extern void SHRUB_MergeCollisionMotionBound__FP4VEC3T0PC5Shrub(float *lo, float *hi, Rec3 *r);

void func_L01_0188C8(float *lo, float *hi)
{
    V3 *b;
    Part *p;
    Part *end;
    Rec2 *r2;
    Rec3 *r3;
    unsigned int i;
    int j;
    int n;

    if (G_pPrimaryCollisionMesh[0] != 0) {
        b = &G_pPrimaryCollisionMesh[0]->min;
        lo[0] = b->x;
        lo[1] = b->y;
        lo[2] = b->z;
        b = &G_pPrimaryCollisionMesh[0]->max;
        hi[0] = b->x;
        hi[1] = b->y;
        hi[2] = b->z;
    } else {
        lo[0] = 1000.0f;
        lo[1] = 1000.0f;
        lo[2] = 1000.0f;
        hi[0] = -1000.0f;
        hi[1] = -1000.0f;
        hi[2] = -1000.0f;
    }
    p = G_UberBOG->parts;
    end = p + G_UberBOG->nparts;
    for (; p != end; p++) {
        MOBY_MergeCollisionMotionBound__FP4VEC3T0PC4Moby(lo, hi, p);
    }
    r2 = G_UberBOG->list2;
    for (i = 0; i < G_UberBOG->cnt2; i++) {
        TIE_MergeCollisionMotionBound__FP4VEC3T0PC3Tie(lo, hi, r2);
        r2 = (Rec2 *)((char *)r2 + 0x64 + r2->n * 8);
    }
    r3 = G_UberBOG->list3;
    n = G_UberBOG->cnt3;
    for (j = 0; j != n; j++) {
        SHRUB_MergeCollisionMotionBound__FP4VEC3T0PC5Shrub(lo, hi, r3);
        r3 = (Rec3 *)((char *)r3 + 0x54 + r3->n * 8);
    }
    lo[0] = lo[0] - 1.0f;
    lo[1] = lo[1] - 1.0f;
    lo[2] = lo[2] - 1.0f;
    hi[0] = hi[0] + 1.0f;
    hi[1] = hi[1] + 1.0f;
    hi[2] = hi[2] + 1.0f;
}
