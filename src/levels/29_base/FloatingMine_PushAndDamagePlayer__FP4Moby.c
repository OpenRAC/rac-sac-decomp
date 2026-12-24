/* FloatingMine_PushAndDamagePlayer__FP4Moby -- 328 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Pushes the player away from the exploding mine and hurts him when he is
 * within five units of it.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos;                       /* 0x30 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x260];
    Moby *moby;                     /* 0x260 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern int G_levelId;
extern float sqrtf(float x);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern void PLAYER_UpdateMovement_manual__FP6PLAYERP4VEC4f(PLAYER *player, VEC4 *direction, float distance);
extern float ENEMYSTATS_GetHazardDamage__F29EnemyStats_GeneralizedHazardsUib(int hazard, unsigned int level, int replay);
extern void PLAYER_Damage__Ff14MobyDamageType18MobyDamageStrengthPC4VEC4T3P4Mobyb(float damage, int type, int strength, const VEC4 *pos, const VEC4 *dir, Moby *source, int force);

static __inline__ void Subtract(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float Length(const VEC4 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void Scale(VEC4 *v, float scale)
{
    v->x = scale * v->x;
    v->y = scale * v->y;
    v->z = scale * v->z;
}

/* Makes the vector one unit long and returns the length it had. */
static __inline__ float Normalize(VEC4 *v)
{
    float length = Length(v);
    float scale = 1.0f / length;

    Scale(v, scale);
    return length;
}

void FloatingMine_PushAndDamagePlayer__FP4Moby(Moby *self)
{
    VEC4 direction;
    float distance;

    Subtract(&direction, &g_pActivePlayer->moby->pos, &self->pos);
    distance = Normalize(&direction);
    direction.w = 0.0f;
    if (distance <= 5.0f) {
        PLAYER_UpdateMovement_manual__FP6PLAYERP4VEC4f(g_pActivePlayer, &direction, 2.0f);
        PLAYER_Damage__Ff14MobyDamageType18MobyDamageStrengthPC4VEC4T3P4Mobyb(
            ENEMYSTATS_GetHazardDamage__F29EnemyStats_GeneralizedHazardsUib(0, G_levelId, GLOBALVARS_IsInReplayMode__Fv()),
            0, 2, &self->pos, &direction, self, 0);
    }
}
