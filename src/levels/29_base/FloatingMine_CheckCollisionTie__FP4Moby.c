/* FloatingMine_CheckCollisionTie__FP4Moby -- 652 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tests the floating mine against the scenery around it. The mine explodes
 * when it touches the piece the player stands on, and is pushed out of the
 * first other piece that has a collision mesh.
 *
 * The two corners of the search box are used again to receive the contact point
 * and the normal of the mesh test. The last 16 bytes of the box are not used here;
 * their presence is inferred from the stack layout only.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX4 {
    float m[4][4];
} MATRIX4;

typedef struct CollisionMesh CollisionMesh;

typedef struct TieClass {
    char pad_00[8];
    const CollisionMesh *mesh;          /* 0x08 */
} TieClass;

typedef struct Tie {
    MATRIX4 matrix;                     /* 0x00 */
    TieClass *type;                     /* 0x40 */
} Tie;

typedef struct Moby {
    float matrix[3][4];                 /* 0x00 */
    VEC3 pos;                           /* 0x30 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x258];
    Tie *groundTie;                     /* 0x258 */
    int groundKind;                     /* 0x25C */
} PLAYER;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

typedef struct WorldGridEntry {
    int unk_00;
    Tie *tie;                           /* 0x04 */
} WorldGridEntry;

typedef struct Box {
    VEC3 low;                           /* 0x00 */
    float unk_0C;
    VEC3 high;                          /* 0x10 */
    float unk_1C;
    float unk_20[4];
} Box;

typedef struct PackedSurfaceInfo {
    int unk_00[4];
} PackedSurfaceInfo;

#define MINE_RADIUS 0.822f

extern PLAYER *g_pActivePlayer;
extern WorldGridEntry **g_dynaGridResults;
extern WorldGrid G_dynaGrid[2];

extern void FloatingMine_Explode__FP4Moby(Moby *self);
extern int WORLDGRID_IntersectBox__FPPC24WorldGridIntersectResultPC9WorldGridPC4VEC3T2ii(WorldGridEntry **results, const WorldGrid *grid, const VEC3 *low, const VEC3 *high, int a, int b);
extern int COL_IntersectSphereWithMesh__FPfP4VEC3T1P17PackedSurfaceInfoPC4VEC3fPC13CollisionMeshPC7MATRIX4i(float *distance, VEC3 *point, VEC3 *normal,
    PackedSurfaceInfo *info, const VEC3 *center, float radius, const CollisionMesh *mesh, const MATRIX4 *matrix, int flags);

static __inline__ WorldGridEntry **Gather(const VEC3 *low, const VEC3 *high, int a, int b)
{
    WorldGridEntry **cursor = g_dynaGridResults;
    WorldGrid *grid = G_dynaGrid;

    do {
        cursor += WORLDGRID_IntersectBox__FPPC24WorldGridIntersectResultPC9WorldGridPC4VEC3T2ii(cursor, grid, low, high, a, b);
        grid++;
    } while (grid < G_dynaGrid + 2);
    return cursor;
}

static __inline__ VEC3 *Low(Box *box)
{
    return &box->low;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Add(VEC3 *v, const VEC3 *d)
{
    v->x += d->x;
    v->y += d->y;
    v->z += d->z;
}

static __inline__ void Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void SetScaled(VEC3 *out, float s, const VEC3 *v)
{
    out->x = s * v->x;
    out->y = s * v->y;
    out->z = s * v->z;
}

int FloatingMine_CheckCollisionTie__FP4Moby(Moby *self)
{
    PLAYER *player = g_pActivePlayer;
    float radius = MINE_RADIUS;
    VEC3 center;
    Box box;
    WorldGridEntry **entry;
    WorldGridEntry **end;
    int count;

    Copy(&center, &self->pos);
    Set(&box.low, center.x - radius, center.y - radius, center.z - radius);
    Set(&box.high, center.x + radius, center.y + radius, center.z + radius);
    count = Gather(Low(&box), &box.high, 0x22A, 0x202) - g_dynaGridResults;
    entry = g_dynaGridResults;
    end = entry + count;
    for (; entry != end; entry++) {
        Tie *tie = (*entry)->tie;
        const CollisionMesh *mesh;
        PackedSurfaceInfo info;
        VEC3 push;
        float distance;

        if (player->groundKind == 3 && tie == player->groundTie) {
            FloatingMine_Explode__FP4Moby(self);
            return 1;
        }
        mesh = tie->type->mesh;
        if (mesh == 0)
            continue;
        if (COL_IntersectSphereWithMesh__FPfP4VEC3T1P17PackedSurfaceInfoPC4VEC3fPC13CollisionMeshPC7MATRIX4i(&distance, &box.high, Low(&box), &info,
                &center, MINE_RADIUS, mesh, &tie->matrix, 0)) {
            if (distance < 0.001f) {
                SetScaled(&push, radius, &box.low);
            } else {
                float scale = radius / distance;

                float dx = box.high.x - center.x;
                float dy = box.high.y - center.y;
                float dz = box.high.z - center.z;

                Set(&push, dx * (1.0f - scale), dy * (1.0f - scale), dz * (1.0f - scale));
            }
            Add(&center, &push);
            Copy(&self->pos, &center);
        }
        break;
    }
    return 0;
}
