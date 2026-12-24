/* HenchbotGondola_GoBoom__FP4Moby13HENCHBOT_BOOM -- 588 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Blows up a gondola henchbot: plays the sound and the effect, damages the mobys around it
 * in the big explosion, and throws its pieces.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Moby Moby;

typedef struct MobyType {
    char pad_00[0x20];
    int (*damage)(Moby *moby, float damage, int type, int strength, const VEC4 *position,
                   const VEC4 *direction, Moby *source); /* 0x20 */
} MobyType;

struct Moby {
    char pad_00[0x20];
    VEC4 forward;                   /* 0x20 */
    VEC4 position;                  /* 0x30 */
    MobyType *type;                 /* 0x40 */
};

extern float sqrtf(float x);
extern void HenchbotShared_PlayExplodeSound__FP4Mobyb(Moby *moby, int big);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(unsigned int id, const VEC4 *position);
extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(
    Moby **out, int max, const VEC4 *position, float radius, int formFlags, int typeFlags,
    int ignoreFlags, int category);
extern void HenchBits_Create__FP4Moby(Moby *moby);

static __inline__ void Subtract(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

/* Normalizes a vector, or takes the fallback when it is too short. */
static __inline__ void NormalizeOr(VEC4 *v, const VEC4 *fallback)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float inv;

    if (len2 < 9.5367431640625e-07f) {
        v->x = fallback->x;
        v->y = fallback->y;
        v->z = fallback->z;
        return;
    }
    inv = 1.0f / sqrtf(len2);
    v->x = inv * v->x;
    v->y = inv * v->y;
    v->z = inv * v->z;
}

void HenchbotGondola_GoBoom__FP4Moby13HENCHBOT_BOOM(Moby *self, int boom)
{
    float damage = 0.0f;
    float radius = 0.0f;
    int strength = 0;

    HenchbotShared_PlayExplodeSound__FP4Mobyb(self, boom == 1);
    if (boom == 0) {
        radius = 0.5f;
        strength = 1;
        FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(22, &self->position);
    } else if (boom == 1) {
        radius = 3.0f;
        strength = 3;
        damage = 5.0f;
        FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(13, &self->position);
    }
    if (damage != 0.0f) {
        Moby *found[16];
        int count = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(
            found, 16, &self->position, radius, 0x129, 0x101, 0x3E, 1);
        int i;

        for (i = 0; i < count; i++) {
            Moby *other = found[i];

            if (other != self && other->type->damage != 0) {
                VEC4 direction;

                Subtract(&direction, &other->position, &self->position);
                direction.w = 0.0f;
                NormalizeOr(&direction, &other->forward);
                other->type->damage(other, damage, 0, strength, &self->position, &direction, self);
            }
        }
    }
    HenchBits_Create__FP4Moby(self);
}
