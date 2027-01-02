/* PowerupAmmo_UpdateBounce__FP4Moby -- 288 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Integrates the ammo pickup's velocity into its position, applies gravity
 * with a clamped vertical speed, then runs the fall timeout, pickup
 * collision and go-to-player checks.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_19B480.c.
 */

typedef struct Phys {
    float vel[3];
} Phys;

typedef struct Moby {
    char pad0[0x30];
    float pos[3];
    char pad3C[0x18];
    Phys *phys;
} Moby;

struct PLAYER;

extern int PowerupShared_IncCheckFallTimeout__FP4Moby(Moby *o);
extern int PowerupAmmo_CheckCollision__FP4MobyPUc(Moby *o, unsigned char *out);
extern void PowerupAmmo_InitGoToPlayer__FP4MobyP6PLAYER(Moby *o, struct PLAYER *player);
extern void PowerupAmmo_CheckAllPlayers__FP4Moby(Moby *o);
extern void PowerupAmmo_DrawGlow__FP4Moby(Moby *o);
extern struct PLAYER *g_pActivePlayer;

static __inline__ void scale3(float *out, float *in, float k)
{
    out[0] = in[0] * k;
    out[1] = in[1] * k;
    out[2] = in[2] * k;
}

static __inline__ void add3(float *a, float *b)
{
    a[0] = a[0] + b[0];
    a[1] = a[1] + b[1];
    a[2] = a[2] + b[2];
}

static __inline__ float *MinF(float *a, float *b)
{
    return (*b < *a) ? b : a;
}

void PowerupAmmo_UpdateBounce__FP4Moby(Moby *o)
{
    float d[3];
    unsigned char kind;
    float limit;
    float *pv;
    Phys *p;

    p = o->phys;
    scale3(d, p->vel, 1.0f / 25.0f);
    add3(o->pos, d);
    pv = &p->vel[1];
    *pv = *pv + -(9.8f * (1.0f / 25.0f));
    limit = 10.0f;
    *pv = *MinF(&limit, pv);
    if (PowerupShared_IncCheckFallTimeout__FP4Moby(o) == 0) {
        if (PowerupAmmo_CheckCollision__FP4MobyPUc(o, &kind) != 0) {
            if (kind == 3) {
                PowerupAmmo_InitGoToPlayer__FP4MobyP6PLAYER(o, g_pActivePlayer);
            }
            *((unsigned char *)o + 0x45) = kind;
        }
        PowerupAmmo_CheckAllPlayers__FP4Moby(o);
        PowerupAmmo_DrawGlow__FP4Moby(o);
    }
}
