/* ShockInSphere__18StaticMidge_StaticPC4VEC3ffP4MobyUiUiUi14MobyDamageType18MobyDamageStrength -- 496 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shocks every moby inside a sphere that can be damaged, except the static midges: damages it,
 * pushed away from the centre, and draws a bolt to the ones that did not ignore the damage and
 * are not shocked already.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC3 left; float lw; VEC3 up; float uw; VEC3 at; float aw; VEC3 pos; float pw; } MATRIX4;
struct Moby;
typedef struct ApeGeomDef { char data[4]; } ApeGeomDef;

typedef struct MobyForm {
    int field_00;
    const ApeGeomDef *geom;         /* 0x04 */
    char pad_08[0xC];
    void *field_14;                 /* 0x14 */
    char pad_18[8];
    unsigned int id;                /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    int field_00;
    const MobyForm *forms;          /* 0x04 */
    int field_08;
    struct Moby *mobys;             /* 0x0C */
    char pad_10[0x10];
    void *damage;                   /* 0x20, the function that damages a moby of the type */
    char pad_24[0xC];
    unsigned int id;                /* 0x30 */
    char pad_34[8];
    unsigned int mobyCount;         /* 0x3C */
} MobyType;

typedef struct Moby {
    MATRIX4 mat;                    /* 0x00 */
    const MobyType *type;           /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char state;            /* 0x45 */
    unsigned char substate;         /* 0x46 */
    unsigned char field_47;
    char pad_48[0xC];
    void *data;                     /* 0x54 */
    void *vars;                     /* 0x58 */
    unsigned int group;             /* 0x5C */
    char pad_60[4];
    union {
        unsigned int flags;         /* 0x64 */
        struct { unsigned char low; } flagBytes;
    } u;
    char pad_68[8];
    float timer;                    /* 0x70 */
    char pad_74[0xC];
} Moby;

extern float sqrtf(float x);
static __inline__ void Vec3Copy(VEC3 *out, const VEC3 *v) { out->x = v->x; out->y = v->y; out->z = v->z; }
static __inline__ void Vec3Sub(VEC3 *out, const VEC3 *a, const VEC3 *b) { out->x = a->x - b->x; out->y = a->y - b->y; out->z = a->z - b->z; }
typedef struct StaticMidge_Static StaticMidge_Static;
extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(Moby **out, int max, const VEC3 *pos, float radius, int formFlags, int typeFlags, int ignoreFlags, int category);
extern int ENEMYSTATS_DamageMoby__FP4MobyUiUiP4VEC3T3T0(Moby *moby, unsigned int enemy, unsigned int attack, const VEC4 *dir, const VEC4 *pos, Moby *source);
extern int ShockBoltData_IsShocking__FP4Moby(Moby *moby);
extern void DrawBoltToTarget__18StaticMidge_StaticP4Moby(StaticMidge_Static *self, Moby *target);

static __inline__ void Normalize(VEC4 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(lengthSq < 9.5367431640625e-07f)) {
        float scale = 1.0f / sqrtf(lengthSq);

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

static __inline__ int Damage(Moby *moby, const VEC4 *d, const VEC4 *c, Moby *source)
{
    return ENEMYSTATS_DamageMoby__FP4MobyUiUiP4VEC3T3T0(moby, 0xF29C4C65, 0xF43EA1E4, d, c, source);
}

static __inline__ int HasDamage(const Moby *moby)
{
    return moby->type->damage != 0;
}

void ShockInSphere__18StaticMidge_StaticPC4VEC3ffP4MobyUiUiUi14MobyDamageType18MobyDamageStrength(StaticMidge_Static *self, const VEC3 *pos, float radius, float damage, Moby *source,
    unsigned int formFlags, unsigned int typeFlags, unsigned int ignoreFlags, int type, int strength)
{
    Moby *mobys[32];
    VEC4 center;
    VEC4 direction;
    int count;
    int i;

    count = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(mobys, 32, pos, radius, formFlags, typeFlags, ignoreFlags, 1);
    center.w = 1.0f;
    Vec3Copy((VEC3 *)&center, pos);
    for (i = 0; i < count; i++) {
        Moby *moby = mobys[i];

        if (HasDamage(moby) && moby->type->id != 0xF29C4C65) {
            direction.w = 1.0f;
            Vec3Sub((VEC3 *)&direction, &moby->mat.pos, pos);
            Normalize(&direction);
            if (Damage(moby, &direction, &center, source) != 1 && !ShockBoltData_IsShocking__FP4Moby(moby))
                DrawBoltToTarget__18StaticMidge_StaticP4Moby(self, moby);
        }
    }
}
