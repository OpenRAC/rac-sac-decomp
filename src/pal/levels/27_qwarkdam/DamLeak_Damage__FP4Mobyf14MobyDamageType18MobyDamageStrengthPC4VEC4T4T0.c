/* DamLeak_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 560 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Lets an object of class 9 hurt an open leak: sprays two bursts of water,
 * flashes the boss bar and takes the damage off the leak and off the boss total.
 */

typedef struct VEC3 {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float z;                                /* 0x08 */
} VEC3;

typedef struct VEC4 VEC4;

typedef struct MobyType {
    char pad_00[0x4B];
    unsigned char kind;                     /* 0x4B */
} MobyType;

typedef struct LeakState {
    char pad_00[0x08];
    float strength;                         /* 0x08 */
    float health;                           /* 0x0C */
    float size;                             /* 0x10 */
    struct Moby *plugger;                   /* 0x14 */
    char pad_18[0x04];
    unsigned int sound;                     /* 0x1C */
    unsigned int loopSound;                 /* 0x20 */
} LeakState;

typedef struct Moby {
    char pad_00[0x20];
    VEC3 up;                                /* 0x20 */
    float field_2C;                         /* 0x2C */
    VEC3 pos;                               /* 0x30 */
    char pad_3C[0x04];
    MobyType *type;                         /* 0x40 */
    char pad_44[0x14];
    LeakState *state;                       /* 0x58 */
    char pad_5C[0x14];
    float timer;                            /* 0x70 */
} Moby;

typedef struct GENPAR_SphereVolume {
    VEC3 center;                            /* 0x00 */
    float minRadius;                        /* 0x0C */
    float maxRadius;                        /* 0x10 */
    float radiusScale;                      /* 0x14 */
} GENPAR_SphereVolume;

extern int D_L27_0020B910;
extern int D_L27_0020B914;
extern char D_L27_0020B9A0[];
extern float D_L27_0020B924;
extern float D_L27_0020B92C;

extern void GENPAR_UVColorRotVelGravEmit__FiPC30GENPAR_UVColorRotVelGravConfigPC19GENPAR_SphereVolumePC4VEC3iff(int emitter, const void *config, const GENPAR_SphereVolume *volume, const VEC3 *velocity, int count, float f0, float f1);
extern void HUDBOSSBAR_Flash__FUif(unsigned int color, float time);
extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id, const void *pos, float f0, float f1, int flag, float f2, float f3, float f4);

static __inline__ void Scale(VEC3 *out, const VEC3 *in, float s)
{
    out->x = in->x * s;
    out->y = in->y * s;
    out->z = in->z * s;
}

static __inline__ void SetSphere(GENPAR_SphereVolume *volume, const VEC3 *center, float minRadius, float maxRadius)
{
    volume->center.x = center->x;
    volume->center.y = center->y;
    volume->center.z = center->z;
    volume->minRadius = minRadius;
    volume->maxRadius = maxRadius;
    volume->radiusScale = volume->minRadius;
}

int DamLeak_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(Moby *self, float damage, int type, int strength, const VEC4 *pos, const VEC4 *dir, Moby *source)
{
    LeakState *state = self->state;
    GENPAR_SphereVolume volume;
    VEC3 velocity;

    if (source == 0 || source->type->kind != 9) {
        return -1;
    }
    if (state->strength <= 0.0f && state->health <= 0.0f) {
        return -1;
    }
    SetSphere(&volume, &self->pos, 0.0f, 0.0f);
    Scale(&velocity, &self->up, 5.0f * (1.0f / 25.0f));
    GENPAR_UVColorRotVelGravEmit__FiPC30GENPAR_UVColorRotVelGravConfigPC19GENPAR_SphereVolumePC4VEC3iff(D_L27_0020B910, D_L27_0020B9A0, &volume, &velocity, 10, 0.0f, 0.0f);
    GENPAR_UVColorRotVelGravEmit__FiPC30GENPAR_UVColorRotVelGravConfigPC19GENPAR_SphereVolumePC4VEC3iff(D_L27_0020B914, D_L27_0020B9A0, &volume, &velocity, 10, 0.0f, 0.0f);
    HUDBOSSBAR_Flash__FUif(0xFF0000FF, 0.75f);
    if (state->strength > 0.0f) {
        state->strength -= damage * D_L27_0020B92C;
        if (state->strength < 0.0f) {
            damage += state->strength;
        }
        D_L27_0020B924 -= damage;
        if (D_L27_0020B924 < 0.0f) {
            D_L27_0020B924 = 0.0f;
        }
    } else {
        state->health -= damage;
        if (state->health < 0.0f) {
            damage += state->health;
        }
        D_L27_0020B924 -= damage;
        if (D_L27_0020B924 < 0.0f) {
            D_L27_0020B924 = 0.0f;
        }
        SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0x6DBE0EA3, 0x07E7EDDA, &self->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
    }
    return 2;
}
