/* DirtTrail_Emit__FP15DirtTrailTroupePC4VEC3 -- 656 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Emits one lump of dirt at a point, with a random heading, size and life, and
 * shows a new instance of the dirt model for it.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct DirtTrailConfig {
    float lifeMin, lifeMax;         /* 0x00, seconds */
    float scaleMin, scaleMax;       /* 0x08 */
} DirtTrailConfig;

typedef struct DirtTrailTroupe {
    char pad_00[0x4C];
    const DirtTrailConfig *config;  /* 0x4C */
} DirtTrailTroupe;

typedef struct ApeObj ApeObj;

typedef struct DirtActor {
    VEC3 right;                     /* 0x00 */
    VEC3 up;                        /* 0x0C */
    VEC3 forward;                   /* 0x18 */
    VEC3 pos;                       /* 0x24 */
    float age;                      /* 0x30 */
    float scale;                    /* 0x34 */
    float scaleEnd;                 /* 0x38 */
    float ageStep;                  /* 0x3C */
    unsigned char unk_40;           /* 0x40 */
    ApeObj *object;                 /* 0x44 */
} DirtActor;

typedef struct VirtualEntry {
    short offset;
    short index;
    ApeObj *(*function)(void *self, int mode);
} VirtualEntry;

typedef struct ApeModel {
    char pad_00[0xC];
    const VirtualEntry *vtable;     /* 0x0C */
} ApeModel;

extern unsigned char D_L27_0020C1B0;
extern struct { ApeModel *model; } D_L27_00342898;
extern const VEC3 G_UpVector;
extern DirtActor *ACTOR_Emit__FPiP12ACTOR_Troupei(int *count, DirtTrailTroupe *troupe, int wanted);
extern void SetVisible__6ApeObjbT1(ApeObj *self, int visible, int recurse);

extern float cosf(float x);
extern float sqrtf(float x);

/* Sine and cosine of an angle between -pi and pi. */
static __inline__ void SinCos(float angle, float *sine, float *cosine)
{
    float c = cosf(angle);
    float s = sqrtf(1.0f - c * c);

    if (angle < 0.0f) {
        s = -s;
    }
    *sine = s;
    *cosine = c;
}

extern int rand(void);

static __inline__ float RandomRange(float min, float max)
{
    float range = max - min;

    return min + range * (rand() * 4.656612873e-10f);
}

static __inline__ void Set(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Scale(VEC3 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

void DirtTrail_Emit__FP15DirtTrailTroupePC4VEC3(DirtTrailTroupe *troupe, const VEC3 *pos)
{
    if (D_L27_0020C1B0) {
        const DirtTrailConfig *config = troupe->config;
        int count;
        DirtActor *actor = ACTOR_Emit__FPiP12ACTOR_Troupei(&count, troupe, 1);

        if (count != 0) {
            Copy(&actor->pos, pos);
            SinCos(RandomRange(-3.1415927f, 3.1415927f), &actor->forward.x, &actor->forward.z);
            actor->forward.y = 0.0f;
            Copy(&actor->up, &G_UpVector);
            Set(&actor->right, actor->forward.z * 0.01f, 0.0f, -actor->forward.x * 0.01f);
            Scale(&actor->up, 0.01f);
            Scale(&actor->forward, 0.01f);
            actor->scale = 0.01f;
            actor->age = 0.0f;
            actor->scaleEnd = RandomRange(config->scaleMin, config->scaleMax);
            actor->ageStep = 1.0f / (RandomRange(config->lifeMin, config->lifeMax) * 25.0f);
            actor->unk_40 = 0;
            actor->object = D_L27_00342898.model->vtable[10].function((char *)D_L27_00342898.model + D_L27_00342898.model->vtable[10].offset, 5);
            SetVisible__6ApeObjbT1(actor->object, 1, 0);
        }
    }
}
