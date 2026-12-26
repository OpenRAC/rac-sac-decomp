/* func_L01_1243F0 -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits the impact particles facing back along the direction of travel and
 * plays the impact sound when there is one.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct ImpactSound {
    float params[4];     /* 0x00 */
    unsigned int sound;  /* 0x10 */
    unsigned char flag;  /* 0x14 */
} ImpactSound;

typedef struct ImpactParams {
    char pad_00[0x74];
    int firecracker; /* 0x74 */
    float scale;     /* 0x78 */
} ImpactParams;

typedef struct Projectile {
    char pad_00[0x1C];
    VEC3 direction; /* 0x1C */
} Projectile;

typedef struct ProjectileType {
    char pad_00[0x1C];
    ImpactParams *impact; /* 0x1C */
    char pad_20[0x18];
    ImpactSound *sound;   /* 0x38 */
} ProjectileType;

extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3T1f(int id, const VEC3 *pos, const VEC3 *dir, float scale);
struct AudioEvent;
extern struct AudioEvent *AudioEvent_Create__FffffPC4VEC3Uib(float a, float b, float c, float d, const VEC3 *pos, unsigned int sound, unsigned char flag);

static __inline__ void Negate(VEC3 *out, const VEC3 *v)
{
    out->x = -v->x;
    out->y = -v->y;
    out->z = -v->z;
}

void func_L01_1243F0(Projectile *self, ProjectileType *type, const VEC3 *pos)
{
    VEC3 dir;
    ImpactSound *sound;

    Negate(&dir, &self->direction);
    FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3T1f(type->impact->firecracker, pos, &dir, type->impact->scale);
    sound = type->sound;
    if (sound != 0) {
        AudioEvent_Create__FffffPC4VEC3Uib(sound->params[0], sound->params[1], sound->params[2], sound->params[3], pos,
                                           sound->sound, sound->flag);
    }
}
