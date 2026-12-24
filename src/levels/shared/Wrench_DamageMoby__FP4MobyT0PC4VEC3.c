/* Wrench_DamageMoby__FP4MobyT0PC4VEC3 -- 388 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Hits a moby with the wrench: the melee damage, doubled for the jump attack,
 * is sent to the handler of its type along the direction from the player to the
 * moby, and the moby is remembered as struck.
 * The replay count is asked for but not used, as in the retail.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Moby Moby;

typedef struct Player {
    char pad_000[0x30];
    VEC3 position;                  /* 0x030 */
    char pad_03C[0xA78];
    short state;                    /* 0xAB4 */
} Player;

typedef struct WrenchShared {
    Moby *struck[16];               /* 0x00 */
    char pad_40[0x86];
    unsigned char count;            /* 0xC6 */
} WrenchShared;

typedef struct WrenchState {
    Player *owner;                  /* 0x00 */
    WrenchShared shared;            /* 0x04 */
} WrenchState;

typedef struct MobyType {
    char pad_00[0x20];
    int (*damage)(Moby *moby, int kind, float amount, int flag, const VEC4 *position, const VEC4 *direction, Moby *source); /* 0x20 */
} MobyType;

struct Moby {
    char pad_00[0x30];
    VEC3 position;                  /* 0x30 */
    char pad_3C[4];
    MobyType *type;                 /* 0x40 */
    char pad_44[2];
    unsigned char phase;            /* 0x46 */
    char pad_47[0x11];
    WrenchState *state;             /* 0x58 */
};

extern int GLOBALVARS_GetReplayCount__Fv(void);
extern float PLAYER_GetBaseMeleeDamage__FP6PLAYER(Player *player);
extern float sqrtf(float x);

/* Gives a flat vector the length asked for unless it is almost zero. */
static __inline__ void SetFlatLength(VEC4 *v, float length)
{
    float scale = v->x * v->x + v->z * v->z;

    if (scale < 9.5367431640625e-07f)
        return;
    scale = length / sqrtf(scale);
    v->x = scale * v->x;
    v->z = scale * v->z;
}

int Wrench_DamageMoby__FP4MobyT0PC4VEC3(Moby *self, Moby *moby, const VEC3 *position)
{
    WrenchState *state = self->state;
    Player *player = state->owner;
    VEC4 direction;
    VEC4 point;
    float damage;
    int result;

    GLOBALVARS_GetReplayCount__Fv();
    damage = PLAYER_GetBaseMeleeDamage__FP6PLAYER(player);
    if (self->phase == 0 && player->state == 16)
        damage *= 2.0f;
    direction.x = moby->position.x - player->position.x;
    direction.z = moby->position.z - player->position.z;
    direction.y = 0.0f;
    direction.w = 0.0f;
    SetFlatLength(&direction, 1.0f);
    point.x = position->x;
    point.y = position->y;
    point.z = position->z;
    point.w = 1.0f;
    result = moby->type->damage(moby, 2, damage, 1, &point, &direction, self);
    state->shared.struck[state->shared.count] = moby;
    state->shared.count++;
    return result;
}
