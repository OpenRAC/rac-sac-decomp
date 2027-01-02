/* GCSHIP_BodyCollide__Fv -- 800 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Pushes the ship out of the world when its body sphere touches something. A
 * push from the front also damages the ship, plays a sound, starts the hit
 * state and tells the touched object about the hit. The new center is limited
 * to the flight area.
 * Ported from OpenRAC/rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_136CE0.c.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Target Target;

typedef struct {
    int kind;
    float amount;
} Hit;

typedef struct {
    int (*notify)(Target *target, VEC3 *point, VEC3 *direction, Hit *hit);
} TargetClass;

struct Target {
    TargetClass *class;
};

typedef struct {
    char pad_00[0x14];
    Target *target; /* 0x14 */
} Contact;

typedef struct {
    char pad_00[0x2C];
    float health;      /* 0x02C */
    char pad_30[0x54];
    VEC3 localCenter;  /* 0x084 */
    char pad_90[0xCC];
    float hitCooldown; /* 0x15C */
} GCSHIP;

extern VEC3 D_L24_003A2EC8;
extern const VEC3 D_L24_0025C890;
extern const VEC3 D_L24_0025C8A0;
extern float D_L24_003A3078[];
extern GCSHIP g_gcship;

extern Contact *GCSWORLD_CollideSphere__FPfP4VEC3T1PC4VEC3fii(float *distance, VEC3 *point, VEC3 *normal, VEC3 *center, float radius, int filter, int flags);
extern void VEC_MulInvertMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC325HintUniformOrthogonalEnum(VEC3 *out, float *m, VEC3 *v, int hint);
extern void GCSHIP_ApplyDamage__Ff(float amount);
extern void GCSSOUND_Play__F17GCSSOUND_SourceIDPC4VEC3P15GCSSOUND_HandlebT3(int source, const VEC3 *pos, void *sound, unsigned char loop, unsigned char force);
extern void GCSHIP_SetState__F14GCSHIP_StateID(int state);
extern void GCSHIP_SetLocalCenter__FPC4VEC3(const VEC3 *center);

static __inline__ void Add(VEC3 *out, VEC3 *a, VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Sub(VEC3 *out, VEC3 *a, VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(VEC3 *out, float s, VEC3 *v)
{
    out->x = s * v->x;
    out->y = s * v->y;
    out->z = s * v->z;
}

static __inline__ void Multiply(VEC3 *out, VEC3 *v, float s)
{
    out->x = v->x * s;
    out->y = v->y * s;
    out->z = v->z * s;
}

static __inline__ void Negate(VEC3 *out, VEC3 *v)
{
    out->x = -v->x;
    out->y = -v->y;
    out->z = -v->z;
}

static __inline__ const float *Clamp(const float *v, const float *lo, const float *hi)
{
    if (*v < *lo) {
        return lo;
    }
    if (*hi < *v) {
        return hi;
    }
    return v;
}

static __inline__ void ClampVector(VEC3 *v, const VEC3 *lo, const VEC3 *hi)
{
    v->x = *Clamp(&v->x, &lo->x, &hi->x);
    v->y = *Clamp(&v->y, &lo->y, &hi->y);
    v->z = *Clamp(&v->z, &lo->z, &hi->z);
}

void GCSHIP_BodyCollide__Fv(void)
{
    VEC3 point;
    VEC3 normal;
    VEC3 push;
    VEC3 delta;
    VEC3 center;
    VEC3 direction;
    Hit hit;
    float distance;
    float factor;
    Contact *contact;
    Target *target;
    int (*notify)(Target *target, VEC3 *point, VEC3 *direction, Hit *hit);

    contact = GCSWORLD_CollideSphere__FPfP4VEC3T1PC4VEC3fii(&distance, &point, &normal, &D_L24_003A2EC8, 3.0f, 1, 0);
    if (contact == 0) {
        return;
    }
    if (distance > 0.001f) {
        Sub(&delta, &point, &D_L24_003A2EC8);
        factor = 1.0f - 3.0f / distance;
        Scale(&push, factor, &delta);
    } else {
        Multiply(&push, &normal, 3.0f);
    }
    VEC_MulInvertMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC325HintUniformOrthogonalEnum(&delta, D_L24_003A3078, &push, 0);
    if (delta.z < -0.5f) {
        if (g_gcship.hitCooldown <= 0.0f) {
            g_gcship.hitCooldown = 25.0f;
            GCSHIP_ApplyDamage__Ff(10.0f);
            GCSSOUND_Play__F17GCSSOUND_SourceIDPC4VEC3P15GCSSOUND_HandlebT3(1, &D_L24_003A2EC8, 0, 0, 0);
            if (g_gcship.health > 0.0f) {
                GCSHIP_SetState__F14GCSHIP_StateID(2);
            }
        }
        target = contact->target;
        notify = target->class->notify;
        if (notify != 0) {
            Negate(&direction, &normal);
            hit.kind = 3;
            hit.amount = 100.0f;
            notify(target, &point, &direction, &hit);
        }
    }
    delta.z = 0.0f;
    Add(&center, &g_gcship.localCenter, &delta);
    ClampVector(&center, &D_L24_0025C890, &D_L24_0025C8A0);
    GCSHIP_SetLocalCenter__FPC4VEC3(&center);
}
