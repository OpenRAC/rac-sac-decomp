/* func_L14_10AA10 -- 1152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sweeps a sphere from one point to another and damages the nearest object
 * found on the way, leaving out the owner of the shot. Returns 1 when something
 * was hit, 0 when the way is free. The type pointer of a found object is tested
 * although it was read through just before, and the damage callback of the
 * nearest object is tested a second time. The result of the two damage calls is
 * not used.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct { float x, y, z, w; } VEC4;

typedef struct MobyForm {
    char pad_00[0x28];
    float centerY;                          /* 0x28 */
    char pad_2C[8];
} MobyForm;

typedef struct MobyType {
    int field_00;
    MobyForm *forms;                        /* 0x04 */
    char pad_08[0x18];
    void *damageCallback;                   /* 0x20 */
    char pad_24[0xC];
    unsigned int id;                        /* 0x30 */
} MobyType;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[4];
    MobyType *type;                         /* 0x40 */
    unsigned char form;                     /* 0x44 */
    char pad_45[0x13];
    struct ShotState *state;                /* 0x58 */
} Moby;

typedef struct ShotState {
    Moby *owner;                            /* 0x00 */
} ShotState;

typedef struct PLAYER {
    char pad_00[0x260];
    Moby *moby;                             /* 0x260 */
} PLAYER;

typedef struct PlayerRef {
    PLAYER *player;                         /* 0x00 */
} PlayerRef;

extern PlayerRef g_pActivePlayer;
extern int G_levelId;
extern unsigned char g_skillPointTempData[];
extern float D_L14_003DA56C;

extern float sqrtf(float x);
extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(Moby **out, int max,
    const VEC3 *pos, float range, int formFlags, int typeFlags, int ignoreFlags, int category);
extern int ENEMYSTATS_DamageMoby__FP4MobyUiUiP4VEC3T3T0(Moby *moby, unsigned int typeId, unsigned int attack,
    VEC3 *dir, VEC3 *pos, Moby *source);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float LengthSquared(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

/* Makes the vector one unit long and returns the length it had. */
static __inline__ float Normalize(VEC3 *v)
{
    float squared = LengthSquared(v);
    float length;
    float inverse;

    if (squared < 9.53674316e-07f) {
        return 0.0f;
    }
    length = sqrtf(squared);
    inverse = 1.0f / length;
    v->x *= inverse;
    v->y *= inverse;
    v->z *= inverse;
    return length;
}

static __inline__ void AddScaled(VEC3 *v, const VEC3 *dir, float scale)
{
    v->x += dir->x * scale;
    v->y += dir->y * scale;
    v->z += dir->z * scale;
}

static __inline__ void GetCenter(VEC3 *out, const Moby *moby)
{
    Copy(out, &moby->pos);
}

int func_L14_10AA10(Moby *self, VEC4 from, VEC4 to)
{
    ShotState *state = self->state;
    Moby *found[8];
    VEC3 dir;
    VEC3 pos;
    float distance;

    Subtract(&dir, (VEC3 *)&to, (VEC3 *)&from);
    distance = Normalize(&dir);
    Copy(&pos, (VEC3 *)&from);
    while (distance > 0.0f) {
        int count = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(found, 8, &pos,
            D_L14_003DA56C, 0x29, 1, 0x83E, 1);

        if (count != 0) {
            Moby *nearest = 0;
            float nearestDistance = 100000.0f;
            VEC3 delta;
            VEC3 center;
            int i;

            for (i = 0; i < count; i++) {
                if (found[i] != state->owner && found[i]->type->damageCallback != 0) {
                    float d;

                    GetCenter(&center, found[i]);
                    if (found[i]->type != 0) {
                        center.y += found[i]->type->forms[found[i]->form].centerY;
                    }
                    Subtract(&delta, &center, (VEC3 *)&from);
                    d = LengthSquared(&delta);
                    if (d < nearestDistance) {
                        nearest = found[i];
                        nearestDistance = d;
                    }
                }
            }
            if (nearest != 0) {
                if (nearest->type->damageCallback != 0) {
                    VEC3 push;

                    Subtract(&push, &self->pos, (VEC3 *)&from);
                    Normalize(&push);
                    if (nearest == g_pActivePlayer.player->moby) {
                        ENEMYSTATS_DamageMoby__FP4MobyUiUiP4VEC3T3T0(nearest, state->owner->type->id, 0x74F4B85A,
                            &push, (VEC3 *)&from, self);
                    } else {
                        ENEMYSTATS_DamageMoby__FP4MobyUiUiP4VEC3T3T0(nearest, state->owner->type->id, 0xADF66495,
                            &push, (VEC3 *)&from, self);
                    }
                    if (G_levelId == 14 && nearest == g_pActivePlayer.player->moby) {
                        g_skillPointTempData[0xD] = 0x80;
                    }
                }
                return 1;
            }
        }
        AddScaled(&pos, &dir, D_L14_003DA56C * 2.0f);
        distance -= D_L14_003DA56C * 2.0f;
    }
    return 0;
}
