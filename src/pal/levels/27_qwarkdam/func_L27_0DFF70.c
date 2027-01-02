/* func_L27_0DFF70 -- 1060 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Updates the object particles of an emitter: each one grows to its full
 * size, stays for a random time, shrinks again and is then removed.
 */

/* One entry of the object's method table. */
typedef struct ApeObjHook {
    char pad_00[0x10];
    short delta;                    /* 0x10 */
    short index;                    /* 0x12 */
    void (*destroy)(void *self);     /* 0x14 */
} ApeObjHook;

typedef struct ApeObj {
    char pad_00[0xC];
    ApeObjHook *hook;               /* 0x0C */
} ApeObj;

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Range {
    float min;                      /* 0x00 */
    float max;                      /* 0x04 */
} Range;

typedef struct Particle {
    VEC3 axis[3];                   /* 0x00 */
    VEC3 pos;                       /* 0x24 */
    float time;                     /* 0x30 */
    float scale;                    /* 0x34 */
    float fullScale;                /* 0x38 */
    float rate;                     /* 0x3C */
    unsigned char phase;            /* 0x40 */
    char pad_41[3];
    ApeObj *obj;                    /* 0x44 */
} Particle;

typedef struct Troupe {
    struct Troupe *next;            /* 0x00 */
    char pad_04[8];
    Particle *particles;            /* 0x0C */
    int count;                      /* 0x10 */
} Troupe;

typedef struct EmitterConfig {
    char pad_00[0x10];
    Range stayTime;                 /* 0x10 */
    Range shrinkTime;               /* 0x18 */
} EmitterConfig;

typedef struct Emitter {
    char pad_00[8];
    Troupe *troupes;                /* 0x08 */
    char pad_0C[0x40];
    EmitterConfig *config;          /* 0x4C */
} Emitter;

extern int rand(void);
extern void SetVisible__6ApeObjbT1(ApeObj *self, int visible, int recurse);

static __inline__ float RandomInRange(const Range *range)
{
    float min = range->min;
    float size = range->max - min;

    return min + size * (rand() * (1.0f / 2147483648.0f));
}

static __inline__ void ScaleVec3(VEC3 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void SetScale(Particle *p, float scale)
{
    float ratio = scale / p->scale;

    p->scale = scale;
    ScaleVec3(&p->axis[0], ratio);
    ScaleVec3(&p->axis[1], ratio);
    ScaleVec3(&p->axis[2], ratio);
}

static __inline__ void DestroyObject(Particle *p)
{
    if (p->obj != 0) {
        SetVisible__6ApeObjbT1(p->obj, 0, 0);
        p->obj->hook->destroy((char *)p->obj + p->obj->hook->delta);
        p->obj = 0;
    }
}

void func_L27_0DFF70(Emitter *self)
{
    EmitterConfig *config = self->config;
    Troupe *troupe;

    for (troupe = self->troupes; troupe != 0; troupe = troupe->next) {
        Particle *p = troupe->particles;
        Particle *end = p + troupe->count;

        do {
            if (p->phase == 0) {
                p->time += p->rate;
                if (p->time > 1.0f)
                    p->time = 1.0f;
                SetScale(p, (p->fullScale - 0.01f) * p->time + 0.01f);
                if (p->time >= 1.0f) {
                    p->time = RandomInRange(&config->stayTime);
                    p->phase = 1;
                }
            } else if (p->phase == 1) {
                p->time -= 1.0f / 25.0f;
                if (p->time <= 0.0f) {
                    p->time = 0.0f;
                    p->rate = 1.0f / (RandomInRange(&config->shrinkTime) * 25.0f);
                    p->phase = 2;
                }
            } else if (p->phase == 2) {
                p->time += p->rate;
                if (p->time > 1.0f)
                    p->time = 1.0f;
                SetScale(p, (0.01f - p->fullScale) * p->time + p->fullScale);
                if (p->time >= 1.0f) {
                    DestroyObject(p);
                    end--;
                    *p = *end;
                    continue;
                }
            }
            p++;
        } while (p != end);
        troupe->count = end - troupe->particles;
    }
}
