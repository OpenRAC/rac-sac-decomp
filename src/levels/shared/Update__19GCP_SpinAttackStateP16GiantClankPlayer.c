/* Update__19GCP_SpinAttackStateP16GiantClankPlayer -- 520 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Spin attack of the giant Clank: at two moments of the animation every enemy in
 * reach is damaged and pushed away from him. The state ends with the animation.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Moby Moby;

typedef struct MobyType {
    char pad_00[0x20];
    void *stats;            /* 0x20 */
} MobyType;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;               /* 0x30 */
    char pad_3C[0x4];
    MobyType *type;         /* 0x40 */
};

typedef struct GiantClankPlayer {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
} GiantClankPlayer;

typedef struct SpinAttackState {
    int unk_00;
    unsigned char hits;     /* 0x04 */
} SpinAttackState;

extern float D_L05_00238150[];
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern unsigned int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(
    Moby **out, int max, const VEC3 *pos, float radius, int formFlags, int typeFlags, int ignoreFlags, int category);
extern void ENEMYSTATS_DamageMoby__FP4MobyUiUiP4VEC3T3T0(Moby *moby, unsigned int damage, unsigned int source,
    VEC3 *direction, VEC3 *origin, Moby *attacker);
extern float sqrtf(float x);

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Normalize(VEC3 *v)
{
    float lengthSquared = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(lengthSquared < 9.53674316e-07f)) {
        float length = sqrtf(lengthSquared);
        float scale = 1.0f / length;

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

int Update__19GCP_SpinAttackStateP16GiantClankPlayer(SpinAttackState *self, GiantClankPlayer *player)
{
    if (self->hits < 2.0f) {
        if (MOBY_GetMobyAnimTime__FPC4Moby(player->moby) >= D_L05_00238150[self->hits]) {
            Moby *found[16];
            unsigned int count;
            unsigned int i;

            self->hits++;
            count = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(
                found, 16, &player->moby->pos, 5.0f, 0x829, 0x801, 2, 1);
            for (i = 0; i < count; i++) {
                Moby *moby = found[i];

                if (moby->type->stats != 0) {
                    VEC3 direction;

                    Subtract(&direction, &moby->pos, &player->moby->pos);
                    Normalize(&direction);
                    ENEMYSTATS_DamageMoby__FP4MobyUiUiP4VEC3T3T0(moby, 0x86E8A1BF, 0xF4A48994,
                        &direction, &player->moby->pos, player->moby);
                }
            }
        }
    }
    return MOBY_CheckMobyAnimDone__FPC4Mobyb(player->moby, 1) ? 0 : -1;
}
