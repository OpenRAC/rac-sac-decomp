/* GCSWORLD_ResetTies__FPC4VEC3 -- 184 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Leaves the current sector, moves every tie to its place relative to the given
 * origin and hides its object.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct ApeObj ApeObj;

typedef struct TieObject {
    char pad_00[0x48];
    ApeObj *object;             /* 0x48 */
} TieObject;

typedef struct Tie {
    char pad_00[0x24];
    VEC3 pos;                   /* 0x24 */
    char pad_30[0x30];
    VEC3 worldPos;              /* 0x60 */
    TieObject *source;          /* 0x6C */
} Tie;                          /* 0x70 */

typedef struct GcsWorld {
    char pad_000[0xE4];
    Tie *ties;                  /* 0x0E4 */
    int tieCount;               /* 0x0E8 */
    char pad_0EC[0xB8];
    void *sector;               /* 0x1A4 */
} GcsWorld;

extern GcsWorld g_gcs_world;

extern void SetVisible__6ApeObjbT1(ApeObj *self, int visible, int recurse);

static __inline__ void SubVec(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

void GCSWORLD_ResetTies__FPC4VEC3(const VEC3 *origin)
{
    Tie *tie = g_gcs_world.ties;
    Tie *end = tie + g_gcs_world.tieCount;

    g_gcs_world.sector = 0;
    for (; tie != end; tie++) {
        SubVec(&tie->pos, &tie->worldPos, origin);
        if (tie->source->object != 0) {
            SetVisible__6ApeObjbT1(tie->source->object, 0, 0);
        }
    }
}
