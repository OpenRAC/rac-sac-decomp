/* Lvl04Barrel_HitClank__FP4Moby -- 384 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tests whether Clank stands inside the box of the rolling barrel; if so, pushes
 * him along the barrel's up axis, damages him and sets the barrel to explode.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct {
    VEC4 row[4];
} MATRIX4;

typedef struct {
    char pad_00[0x80];
    float speed;                /* 0x80 */
} BarrelState;

typedef struct {
    char pad_00[0x20];
    VEC4 up;                    /* 0x20 */
    VEC4 pos;                   /* 0x30 */
    char pad_40[5];
    unsigned char mode;         /* 0x45 */
    char pad_46[0x58 - 0x46];
    BarrelState *state;         /* 0x58 */
} Moby;

typedef struct {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x2C8 - 0x3C];
    VEC3 push;                  /* 0x2C8 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern const VEC3 D_L10_002AED00;
extern const VEC3 D_L10_002AED10;

extern void VEC_InvertMat4x3__FP7MATRIX4PC7MATRIX419HintOrthonormalEnum(MATRIX4 *out, const MATRIX4 *m, int hint);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern unsigned char TestPointWithAABBCE__FPC4VEC3N20f(const VEC3 *point, const VEC3 *center, const VEC3 *extent, float radius);
extern int PLAYER_Damage__Ff14MobyDamageType18MobyDamageStrengthPC4VEC4T3P4Mobyb(float amount, int type, int strength, const VEC4 *pos, const VEC4 *dir, Moby *moby, int flag);

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float s)
{
    out->x = s * v->x;
    out->y = s * v->y;
    out->z = s * v->z;
}

static __inline__ unsigned char IsInBox(const VEC3 *point, const VEC3 *min, const VEC3 *max)
{
    VEC3 center;
    VEC3 extent;

    Add(&center, min, max);
    Scale(&center, &center, 0.5f);
    Sub(&extent, max, &center);
    return TestPointWithAABBCE__FPC4VEC3N20f(point, &center, &extent, 0.0f);
}

void Lvl04Barrel_HitClank__FP4Moby(Moby *self)
{
    BarrelState *state = self->state;
    MATRIX4 inverse;
    VEC3 local;

    VEC_InvertMat4x3__FP7MATRIX4PC7MATRIX419HintOrthonormalEnum(&inverse, (const MATRIX4 *)self, 0);
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&local, &inverse, &g_pActivePlayer->pos);
    if (IsInBox(&local, &D_L10_002AED10, &D_L10_002AED00)) {
        VEC3 push;

        Scale(&push, (const VEC3 *)&self->up, state->speed * 2.0f);
        Add(&g_pActivePlayer->push, &g_pActivePlayer->push, &push);
        PLAYER_Damage__Ff14MobyDamageType18MobyDamageStrengthPC4VEC4T3P4Mobyb(7.0f, 0, 2, &self->pos, &self->up, self, 0);
        self->mode = 3;
    }
}
