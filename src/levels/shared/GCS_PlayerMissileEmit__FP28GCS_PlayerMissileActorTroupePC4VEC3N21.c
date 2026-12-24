/* GCS_PlayerMissileEmit__FP28GCS_PlayerMissileActorTroupePC4VEC3N21 -- 1280 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits one player missile behind the given point: sets up its axes, a random
 * spin and two random rings around its course, and creates its visible object.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_121568.c.
 */

typedef struct ApeObj ApeObj;

typedef struct {
    short delta;
    short index;
    ApeObj *(*function)(void *self, int mode);
} VEntry;

typedef struct {
    char pad00[0x50];
    VEntry instantiate; /* 0x50 */
} ApeObjVtable;

struct ApeObj {
    char pad00[0xC];
    ApeObjVtable *vtable; /* 0x0C */
};

typedef struct {
    char pad00[0x10];
    ApeObj *object; /* 0x10 */
} ObjectSource;

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    char pad00[0xC];
    float scale;
    char pad10[0x1C];
    float courseRadiusMin;
    float courseRadiusMax;
    float angleMin;
    float angleMax;
    float radiusMin;
    float radiusMax;
    float phaseMin;
    float phaseMax;
} Settings;

typedef struct {
    char pad00[0x1C];
    ObjectSource *source; /* 0x1C */
    char pad20[4];
    Settings *settings; /* 0x24 */
    char pad28[8];
    float length; /* 0x30 */
} GCS_PlayerMissileActorTroupe;

typedef struct {
    float x;
    float y;
    float cosine;
    float sine;
} Ring;

typedef struct {
    VEC3 right;
    VEC3 up;
    VEC3 direction;
    VEC3 origin;
    VEC3 start;
    float age;
    VEC3 target;
    VEC3 end;
    void *trail;
    float cosine;
    float sine;
    float radius;
    Ring rings[2];
    ApeObj *object;
} Particle;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern void SetVisible__6ApeObjbT1(ApeObj *self, int visible, int recurse);
extern Particle *ACTOR_Emit__FPiP12ACTOR_Troupei(int *out, GCS_PlayerMissileActorTroupe *emitter, int count);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(VEC3 *right, VEC3 *up, const VEC3 *direction);

static __inline__ ApeObj *Instantiate(ApeObj *self, int mode)
{
    const VEntry *entry = &self->vtable->instantiate;

    return entry->function((char *)self + entry->delta, mode);
}

static __inline__ void MulAdd(VEC3 *d, const VEC3 *a, const VEC3 *b, float k)
{
    d->x = a->x + b->x * k;
    d->y = a->y + b->y * k;
    d->z = a->z + b->z * k;
}

static __inline__ void Copy(VEC3 *d, const VEC3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ float RandRange(float lo, float hi)
{
    float range = hi - lo;

    return lo + range * ((float)rand() * 4.656612873077393e-10f);
}

static __inline__ float SineOf(float angle, float cosine)
{
    float square = 1.0f - cosine * cosine;
    float sine = sqrtf(square);

    if (angle < 0.0f)
        sine = -sine;
    return sine;
}

static __inline__ void SetRotation(float *outSine, float *outCosine, float angle)
{
    float cosine = cosf(angle);
    float sine = SineOf(angle, cosine);

    *outSine = sine;
    *outCosine = cosine;
}

static __inline__ float WrapAngle(float angle)
{
    if (angle > 3.1415927410125732f)
        angle -= 6.2831854820251465f;
    else if (angle < -3.1415927410125732f)
        angle += 6.2831854820251465f;
    return angle;
}

void GCS_PlayerMissileEmit__FP28GCS_PlayerMissileActorTroupePC4VEC3N21(GCS_PlayerMissileActorTroupe *emitter, const VEC3 *position, const VEC3 *direction, const VEC3 *target)
{
    Settings *settings = emitter->settings;
    int created;
    Particle *p;

    p = ACTOR_Emit__FPiP12ACTOR_Troupei(&created, emitter, 1);
    if (created != 0) {
        float length = emitter->length;
        VEC3 start;
        float angle;
        int bits;
        int sign;
        int turnSign;
        unsigned int i;

        MulAdd(&start, position, direction, -length);
        p->age = 1.0f;
        p->trail = 0;
        VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(&p->right, &p->up, direction);
        Copy(&p->direction, direction);
        Copy(&p->start, &start);
        Copy(&p->origin, &start);
        Copy(&p->target, target);
        bits = rand() >> 15;
        turnSign = (bits & 1) * 2;
        angle = RandRange(settings->angleMin, settings->angleMax) * (float)(1 - turnSign);
        p->radius = settings->scale * RandRange(settings->courseRadiusMin, settings->courseRadiusMax);
        SetRotation(&p->sine, &p->cosine, angle);
        sign = 1 - (bits & 2);
        for (i = 0; i < 2; i++) {
            float turn = RandRange(-3.1415927410125732f, 3.1415927410125732f);
            float phase = RandRange(settings->phaseMin, settings->phaseMax) * (float)sign;
            float radius = settings->scale * RandRange(settings->radiusMin, settings->radiusMax);
            float cosine = cosf(turn);
            float sine = SineOf(turn, cosine);

            p->rings[i].x = cosine * radius;
            p->rings[i].y = sine * radius;
            SetRotation(&p->rings[i].sine, &p->rings[i].cosine, WrapAngle(phase - angle));
        }
        MulAdd(&p->end, &p->start, &p->direction, length);
        p->object = Instantiate(emitter->source->object, 5);
        SetVisible__6ApeObjbT1(p->object, 1, 0);
    }
}
