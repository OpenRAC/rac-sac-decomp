/* GCSWORLD_PostUpdate__Fv -- 2572 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the collision world's debug views: the collider counts, the grid with its
 * occupied cells, and the capsule, swept sphere and triangle tests along a line
 * that can be made to follow the camera.
 */

#define GRID_LEFT (-96.0f)
#define GRID_TOP (-48.0f)

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX43 {
    VEC3 row[4];
} MATRIX43;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct ColFileTriangle {
    unsigned short index[3];    /* 0x00 */
    char pad_06[0x46];
} ColFileTriangle;

typedef struct Collider Collider;

typedef struct Callbacks {
    char pad_00[0x1C];
    int (*intersectCapsule)(float *, float *, VEC3 *, VEC3 *, Collider *, const VEC3 *,
                            const VEC3 *, float, float);                                    /* 0x1C */
    int (*intersectSweptSphere)(float *, VEC3 *, VEC3 *, Collider *, const VEC3 *,
                                const VEC3 *, float, float);                                /* 0x20 */
} Callbacks;

struct Collider {
    const Callbacks *callbacks;
};

typedef struct GCSWORLD_Collider {
    VEC3 center;                /* 0x00 */
    float radius;               /* 0x0C */
    int flags;                  /* 0x10 */
    Collider *object;           /* 0x14 */
} GCSWORLD_Collider;

typedef struct ColliderList {
    GCSWORLD_Collider *items;   /* 0x00 */
    int count;                  /* 0x04 */
} ColliderList;

/* The world: a grid of 8 rows by 16 columns of collider lists. */
typedef struct GCSWORLD {
    char pad_00[0x16C];
    unsigned char field_16C;    /* 0x16C */
    ColliderList *cells;        /* 0x170 */
    ColliderList global;        /* 0x174 */
    GCSWORLD_Collider **found;  /* 0x17C */
} GCSWORLD;

extern GCSWORLD g_gcs_world;
extern MATRIX43 D_L24_003A3078;             /* grid to world */
extern MATRIX4 g_cam_worldMat;
extern const MATRIX43 g_identityMatrix43;
extern const MATRIX4 g_identityMatrix;

extern unsigned char D_L24_002274AC;        /* show the grid */
extern float D_L24_002274B0;                /* grid height */
extern unsigned char D_L24_002274B4;        /* show the counts */
extern VEC3 D_L24_002274B8;                 /* test origin */
extern VEC3 D_L24_002274C8;                 /* test direction */
extern float D_L24_002274D4;                /* test length */
extern float D_L24_002274D8;                /* test radius */
extern unsigned char D_L24_002274DC;        /* follow the camera */
extern unsigned char D_L24_002274DD;        /* test a capsule */
extern unsigned char D_L24_002274DE;        /* test a swept sphere */
extern unsigned char D_L24_002274DF;        /* test a triangle */
extern VEC3 D_L24_002274E0[3];              /* test triangle */
extern const char D_L24_00259B98[];         /* "World: S %d, L %d" */

extern unsigned int CONTROLLER_GetButtonsPressed__FUi(unsigned int pad);
extern void DEBUGDRAW_PrintDropText__FiiUiUie(int x, int y, unsigned int color, unsigned int shadow, const char *format, ...);
extern void DEBUGDRAW_DrawLineSegment__FPC4VEC3T0Uib(const VEC3 *from, const VEC3 *to, unsigned int color, int depth);
extern void DEBUGDRAW_DrawSphere__FPC4VEC3fUi(const VEC3 *pos, float radius, unsigned int color);
extern void DEBUGDRAW_DrawCapsule__FPC4VEC3T0ffUi(const VEC3 *from, const VEC3 *to, float radius0, float radius1, unsigned int color);
extern void DEBUGDRAW_DrawTriangle__FPC4VEC3N20UiPC7MATRIX4(const VEC3 *a, const VEC3 *b, const VEC3 *c, unsigned int color, const MATRIX4 *m);
extern int GCSWORLD_FindInCapsule__FPC4VEC3T0ffii(const VEC3 *origin, const VEC3 *direction, float length, float radius, int mask, int value);
extern void GetLocalToLineMatrix__FP8MATRIX43PC8MATRIX43PC4VEC3T2(MATRIX43 *out, const MATRIX43 *m, const VEC3 *origin, const VEC3 *direction);
extern void VEC_MulMat4Vec3Array__FP4VEC3PC8MATRIX43PC4VEC3i(VEC3 *out, const MATRIX43 *m, const VEC3 *v, int n);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern const ColFileTriangle *COL_IntersectSweptSphereWithMeshLocal__FPfT0fPC15ColFileTriangleiPC4VEC3(
    float *distance, float *weights, float length, const ColFileTriangle *triangles, int count, const VEC3 *verts);

static __inline__ void Set(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void Copy(VEC3 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

/* The camera's position and forward axis. */
static __inline__ void GetViewLine(VEC3 *origin, VEC3 *direction, const MATRIX4 *camera)
{
    Copy(origin, &camera->row[3]);
    Copy(direction, &camera->row[2]);
}

static __inline__ void Scale(VEC3 *out, const VEC3 *in, float s)
{
    Set(out, in->x * s, in->y * s, in->z * s);
}

/* The point at distance t along a line. */
static __inline__ void Along(VEC3 *out, const VEC3 *origin, const VEC3 *direction, float t)
{
    Set(out, origin->x + direction->x * t, origin->y + direction->y * t, origin->z + direction->z * t);
}

/* One line of the grid, between two points of its plane. */
#define DRAW_GRID_LINE(toWorld, x0, y0, x1, y1) \
    { \
        VEC3 local[2]; \
        VEC3 world[2]; \
    \
        local[0].x = (x0); \
        local[0].y = (y0); \
        local[0].z = D_L24_002274B0; \
        local[1].x = (x1); \
        local[1].y = (y1); \
        local[1].z = D_L24_002274B0; \
        VEC_MulMat4Vec3Array__FP4VEC3PC8MATRIX43PC4VEC3i(world, toWorld, local, 2); \
        DEBUGDRAW_DrawLineSegment__FPC4VEC3T0Uib(&world[0], &world[1], 0xFF00FF00, 0); \
    }

void GCSWORLD_PostUpdate__Fv(void)
{
    g_gcs_world.field_16C = 0;
    if (D_L24_002274B4) {
        int total = 0;
        int i;

        for (i = 0; i < 128; i++)
            total += g_gcs_world.cells[i].count;
        DEBUGDRAW_PrintDropText__FiiUiUie(10, 245, 0xFFFFFFFF, 0xFF000000, D_L24_00259B98, total, g_gcs_world.global.count);
    }
    if (D_L24_002274AC) {
        const MATRIX43 *toWorld = &D_L24_003A3078;
        int row;

        {
            int i;

            for (i = 0; i <= 16; i++) {
                DRAW_GRID_LINE(toWorld, i * 12.0f + GRID_LEFT, GRID_TOP, i * 12.0f + GRID_LEFT, -GRID_TOP);
            }
        }
        {
            int i;

            for (i = 0; i <= 8; i++) {
                DRAW_GRID_LINE(toWorld, GRID_LEFT, i * 12.0f + GRID_TOP, -GRID_LEFT, i * 12.0f + GRID_TOP);
            }
        }
        for (row = 0; row < 8; row++) {
            int col;

            for (col = 0; col < 16; col++) {
                ColliderList *cell = g_gcs_world.cells + (row * 16 + col);

                if (cell->count > 0) {
                    float x0 = col * 12.0f + GRID_LEFT;
                    float y0 = row * 12.0f + GRID_TOP;
                    float x1 = (col + 1) * 12.0f + GRID_LEFT;
                    float y1 = (row + 1) * 12.0f + GRID_TOP;
                    float z = D_L24_002274B0 - 0.1f;
                    VEC3 local[4];
                    VEC3 world[4];
                    unsigned int i;

                    Set(&local[0], x0, y0, z);
                    Set(&local[1], x1, y0, z);
                    Set(&local[2], x1, y1, z);
                    Set(&local[3], x0, y1, z);
                    VEC_MulMat4Vec3Array__FP4VEC3PC8MATRIX43PC4VEC3i(world, toWorld, local, 4);
                    for (i = 0; i < 4; i++)
                        DEBUGDRAW_DrawLineSegment__FPC4VEC3T0Uib(&world[i], &world[(i + 1) & 3], 0xFFFF0000, 0);
                }
            }
        }
    }
    if (D_L24_002274DD) {
        GCSWORLD_Collider **slot;
        GCSWORLD_Collider **end;
        int count;

        if (CONTROLLER_GetButtonsPressed__FUi(0x10) & 2)
            D_L24_002274DC ^= 1;
        if (D_L24_002274DC) {
            GetViewLine(&D_L24_002274B8, &D_L24_002274C8, &g_cam_worldMat);
        }
        count = GCSWORLD_FindInCapsule__FPC4VEC3T0ffii(&D_L24_002274B8, &D_L24_002274C8, D_L24_002274D4, D_L24_002274D8, 0, 0);
        slot = g_gcs_world.found;
        end = slot + count;
        for (; slot != end; slot++) {
            Collider *collider = (*slot)->object;
            const Callbacks *callbacks = collider->callbacks;

            if (callbacks->intersectCapsule != 0) {
                float distance;
                float along;
                VEC3 point;
                VEC3 normal;

                if (callbacks->intersectCapsule(&distance, &along, &point, &normal, collider, &D_L24_002274B8, &D_L24_002274C8,
                                                D_L24_002274D4, D_L24_002274D8))
                    DEBUGDRAW_DrawSphere__FPC4VEC3fUi(&point, 0.25f, 0xFF00FF00);
            }
        }
        {
            VEC3 tip;

            Along(&tip, &D_L24_002274B8, &D_L24_002274C8, D_L24_002274D4);
            DEBUGDRAW_DrawCapsule__FPC4VEC3T0ffUi(&D_L24_002274B8, &tip, D_L24_002274D8, D_L24_002274D8, 0xFFFF0000);
        }
    }
    if (D_L24_002274DE) {
        GCSWORLD_Collider **slot;
        GCSWORLD_Collider **end;
        float distance;
        int count;

        if (CONTROLLER_GetButtonsPressed__FUi(0x10) & 2)
            D_L24_002274DC ^= 1;
        if (D_L24_002274DC) {
            GetViewLine(&D_L24_002274B8, &D_L24_002274C8, &g_cam_worldMat);
        }
        distance = D_L24_002274D4;
        count = GCSWORLD_FindInCapsule__FPC4VEC3T0ffii(&D_L24_002274B8, &D_L24_002274C8, distance, D_L24_002274D8, 0, 0);
        slot = g_gcs_world.found;
        end = slot + count;
        for (; slot != end; slot++) {
            Collider *collider = (*slot)->object;
            const Callbacks *callbacks = collider->callbacks;

            if (callbacks->intersectSweptSphere != 0) {
                VEC3 point;
                VEC3 normal;

                if (callbacks->intersectSweptSphere(&distance, &point, &normal, collider, &D_L24_002274B8, &D_L24_002274C8,
                                                    distance, D_L24_002274D8))
                    DEBUGDRAW_DrawSphere__FPC4VEC3fUi(&point, 0.25f, 0xFF00FF00);
            }
        }
        {
            VEC3 tip;

            Along(&tip, &D_L24_002274B8, &D_L24_002274C8, distance);
            DEBUGDRAW_DrawCapsule__FPC4VEC3T0ffUi(&D_L24_002274B8, &tip, D_L24_002274D8, D_L24_002274D8,
                                                  distance < D_L24_002274D4 ? 0xFFFFFFFF : 0xFF0000FF);
        }
    }
    if (D_L24_002274DF) {
        MATRIX43 toLine;
        VEC3 verts[3];
        float weights[3];
        ColFileTriangle triangle;
        VEC3 point;
        const ColFileTriangle *hit;
        float distance;
        float radius;
        float scale;
        int i;

        if (CONTROLLER_GetButtonsPressed__FUi(0x10) & 2)
            D_L24_002274DC ^= 1;
        if (D_L24_002274DC) {
            GetViewLine(&D_L24_002274B8, &D_L24_002274C8, &g_cam_worldMat);
        }
        distance = D_L24_002274D4;
        radius = D_L24_002274D8;
        scale = 1.0f / radius;
        GetLocalToLineMatrix__FP8MATRIX43PC8MATRIX43PC4VEC3T2(&toLine, &g_identityMatrix43, &D_L24_002274B8, &D_L24_002274C8);
        for (i = 0; i < 4; i++)
            Scale(&toLine.row[i], &toLine.row[i], scale);
        triangle.index[0] = 0;
        triangle.index[1] = 1;
        triangle.index[2] = 2;
        DEBUGDRAW_DrawTriangle__FPC4VEC3N20UiPC7MATRIX4(&D_L24_002274E0[0], &D_L24_002274E0[1], &D_L24_002274E0[2], 0xFF00FFFF, 0);
        VEC_MulMat4Vec3Array__FP4VEC3PC8MATRIX43PC4VEC3i(verts, &toLine, D_L24_002274E0, 3);
        distance *= scale;
        hit = COL_IntersectSweptSphereWithMeshLocal__FPfT0fPC15ColFileTriangleiPC4VEC3(&distance, weights, distance, &triangle, 1, verts);
        if (hit != 0) {
            const VEC3 *a = &D_L24_002274E0[hit->index[0]];
            const VEC3 *b = &D_L24_002274E0[hit->index[1]];
            const VEC3 *c = &D_L24_002274E0[hit->index[2]];

            Set(&point, a->x * weights[0] + b->x * weights[1] + c->x * weights[2],
                a->y * weights[0] + b->y * weights[1] + c->y * weights[2],
                a->z * weights[0] + b->z * weights[1] + c->z * weights[2]);
            VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&point, &g_identityMatrix, &point);
            DEBUGDRAW_DrawSphere__FPC4VEC3fUi(&point, 0.25f, 0xFF00FF00);
        }
        distance *= radius;
        Along(&point, &D_L24_002274B8, &D_L24_002274C8, distance);
        DEBUGDRAW_DrawCapsule__FPC4VEC3T0ffUi(&D_L24_002274B8, &point, D_L24_002274D8, D_L24_002274D8, hit ? 0xFFFFFFFF : 0xFF0000FF);
    }
}
