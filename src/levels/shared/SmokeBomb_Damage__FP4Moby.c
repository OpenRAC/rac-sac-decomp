/* SmokeBomb_Damage__FP4Moby -- 612 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Damages every object close to the smoke bomb once, away from the bomb and with
 * a part of the melee damage of the player. The objects are noted in a list
 * that holds thirty-two of them.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct PLAYER PLAYER;
typedef struct Moby Moby;

typedef struct MobyType {
    char pad_00[0x20];
    int (*damage)(Moby *moby, float damage, int type, int strength, const VEC4 *pos, const VEC4 *dir,
                  Moby *source);        /* 0x20 */
} MobyType;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;                           /* 0x30 */
    char pad_3C[0x4];
    MobyType *type;                     /* 0x40 */
};

extern unsigned int D_L01_0026C9E4;
extern Moby *D_L01_003B28A0[32];
extern PLAYER *g_pActivePlayer;

extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(Moby **found, int max,
    const VEC3 *center, float radius, int a, int b, int c, int category);

extern float PLAYER_GetBaseMeleeDamage__FP6PLAYER(PLAYER *player);
extern float sqrtf(float x);

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Subtract(VEC4 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

/* Leaves vectors that are almost zero alone. */
static __inline__ void Normalize(VEC4 *out, const VEC4 *in)
{
    float lengthSq = in->x * in->x + in->y * in->y + in->z * in->z;
    float scale;

    if (lengthSq < 9.53674316e-07f)
        return;
    scale = 1.0f / sqrtf(lengthSq);
    out->x = in->x * scale;
    out->y = in->y * scale;
    out->z = in->z * scale;
}

void SmokeBomb_Damage__FP4Moby(Moby *self)
{
    Moby *found[32];
    VEC4 pos;
    VEC4 dir;
    float damage;
    int count;
    int i;
    int j;
    const VEC3 *center;

    if ((unsigned int)D_L01_0026C9E4 >= 32)
        return;
    center = &self->pos;
    count = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(found, 32, center, 0.5f,
        0x69, 1, 0x36, 1);
    pos.w = 1.0f;
    Copy((VEC3 *)&pos, center);
    damage = PLAYER_GetBaseMeleeDamage__FP6PLAYER(g_pActivePlayer) * 0.7f;
    for (i = 0; i < count; i++) {
        Moby *moby = found[i];

        if (moby->type->damage == 0)
            continue;
        for (j = 0; j < (int)D_L01_0026C9E4; j++) {
            if (D_L01_003B28A0[j] == moby)
                goto next;
        }
        dir.w = 1.0f;
        Subtract(&dir, &moby->pos, center);
        Normalize(&dir, &dir);
        moby->type->damage(moby, damage, 0, 1, &pos, &dir, self);
        D_L01_003B28A0[D_L01_0026C9E4] = moby;
        D_L01_0026C9E4++;
        if ((unsigned int)D_L01_0026C9E4 >= 32)
            break;
next: ;
    }
}
