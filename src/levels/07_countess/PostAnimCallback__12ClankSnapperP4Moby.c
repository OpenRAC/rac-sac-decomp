/* PostAnimCallback__12ClankSnapperP4Moby -- 364 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Holds the player on the snapper's root bone with the axes of its matrix
 * rotated, kills him and starts the kill effect. The hit position
 * starts as the origin and all its coordinates are then written.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct MATRIX4 { VEC4 row[4]; } MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;             /* 0x00 */
} Moby;

typedef struct PLAYER {
    char pad_000[0x278];
    float maxHealth;            /* 0x278 */
} PLAYER;

struct ClankSnapper;

typedef struct SnapperVtbl {
    char pad_00[0x10];
    short killDelta;            /* 0x10 */
    short killIndex;            /* 0x12 */
    void (*killEffect)(struct ClankSnapper *self, struct Moby *moby); /* 0x14 */
    char pad_18[0x8];
    short effectDelta;          /* 0x20 */
    short effectIndex;          /* 0x22 */
    void (*effect)(struct ClankSnapper *self, struct Moby *moby); /* 0x24 */
} SnapperVtbl;

typedef struct ClankSnapper {
    char pad_00[0x8];
    const SnapperVtbl *vtbl;    /* 0x08 */
} ClankSnapper;

extern PLAYER *g_pActivePlayer;

extern void MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(const Moby *moby, MATRIX4 *mtx, unsigned int bone, int flag, int t);
extern void PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(PLAYER *player, const MATRIX4 *matrix);
extern int PLAYER_Damage__Ff14MobyDamageType18MobyDamageStrengthPC4VEC4T3P4Mobyb(float amount, int type, int strength, const VEC4 *pos, const VEC4 *dir, Moby *source, int flag);

static __inline__ void CopyVec(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

/* Moves each axis of a matrix one row up, the first one to the end. */
static __inline__ void RotateAxes(MATRIX4 *m)
{
    VEC4 first;

    CopyVec(&first, &m->row[0]);
    CopyVec(&m->row[0], &m->row[1]);
    CopyVec(&m->row[1], &m->row[2]);
    CopyVec(&m->row[2], &first);
}

static __inline__ void Add(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

void PostAnimCallback__12ClankSnapperP4Moby(ClankSnapper *self, Moby *moby)
{
    MATRIX4 matrix;

    MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(moby, &matrix, 0, 1, 0);
    RotateAxes(&matrix);
    PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(g_pActivePlayer, &matrix);
    {
        VEC4 hit = { 0.0f, 0.0f, 0.0f, 1.0f };

        Add(&hit, &moby->matrix.row[3], &moby->matrix.row[2]);

        PLAYER_Damage__Ff14MobyDamageType18MobyDamageStrengthPC4VEC4T3P4Mobyb(g_pActivePlayer->maxHealth * 1.25f, 0, 0, &hit, 0, moby, 0);
    }
    self->vtbl->killEffect((ClankSnapper *)((char *)self + self->vtbl->killDelta), moby);
}
