/* HoloMonocle_CanDuplicate__FP4MobyT0iiii -- 436 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Says whether the enemy in the view of the holo-monocle can be copied: 0 when
 * it can, otherwise the reason (partly outside, too small, too large, not in
 * the middle, or seen from the wrong side). The w component of the aim direction
 * is copied with the others and never read.
 */

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct PLAYER PLAYER;

typedef struct MonocleEnemyInfo {
    char pad_000[0x38];
    float maxFacing;                /* 0x038 */
    char pad_03C[0x144];
} MonocleEnemyInfo;

typedef struct MonocleState {
    char pad_00[0xE8];
    int enemy;                      /* 0xE8 */
} MonocleState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x18];
    MonocleState *state;            /* 0x58 */
} Moby;

extern PLAYER *g_pActivePlayer;
extern const MonocleEnemyInfo D_L01_003ACEB8[];

extern const MATRIX4 *PLAYER_GetAimMatrix__FP6PLAYER(PLAYER *player);
extern float sqrtf(float x);

static __inline__ float Length(const VEC4 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void Scale(VEC3 *out, const VEC4 *v, float scale)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

static __inline__ void Normalize(VEC3 *out, const VEC4 *v)
{
    float length = Length(v);

    Scale(out, v, 1.0f / length);
}

int HoloMonocle_CanDuplicate__FP4MobyT0iiii(Moby *self, Moby *target, int left, int top, int right, int bottom)
{
    MonocleState *state = self->state;
    const MonocleEnemyInfo *enemy = &D_L01_003ACEB8[state->enemy];
    VEC4 aim = PLAYER_GetAimMatrix__FP6PLAYER(g_pActivePlayer)->forward;
    VEC3 facing;
    int width;

    Normalize(&facing, &target->matrix.forward);
    if (aim.x * facing.x + aim.y * facing.y + aim.z * facing.z > enemy->maxFacing) {
        return 5;
    }
    if (left > 240 || right < 240) {
        return 4;
    }
    width = right - left;
    if (width < 60) {
        return 2;
    }
    if (width > 272) {
        return 3;
    }
    if (left < 0 || top < 0 || right > 480 || bottom > 272) {
        return 1;
    }
    return 0;
}
