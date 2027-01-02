/* GadgetBotPanel_Update__FP4Mobyf -- 508 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Makes a broken panel spit a burst of sparks at random intervals.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct PanelState {
    int sparking;                   /* 0x00 */
} PanelState;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    char pad_40[0x18];
    PanelState *state;              /* 0x58 */
    char pad_5C[0x14];
    float timer;                    /* 0x70 */
} Moby;

typedef struct SPARK_Config SPARK_Config;

typedef struct SPARK_WedgeEmitter {
    VEC3 forward;                   /* 0x00 */
    VEC3 left;                      /* 0x0C */
    VEC3 up;                        /* 0x18 */
    VEC3 pos;                       /* 0x24 */
    float minSpeed;                 /* 0x30 */
    float maxSpeed;                 /* 0x34 */
    float yawRange;                 /* 0x38 */
    float pitchRange;               /* 0x3C */
    float floorHeight;              /* 0x40 */
    float scale;                    /* 0x44 */
    const SPARK_Config *config;     /* 0x48 */
} SPARK_WedgeEmitter;

extern const VEC3 D_L04_002CCF00;       /* spark origin in panel space */
extern const SPARK_Config D_L04_002CCF10;
extern int D_L04_00289CA4;              /* spark particle emitter */

extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(VEC3 *up, VEC3 *left, const VEC3 *forward);
extern void EmitParticles__FiPC18SPARK_WedgeEmitteriff(int emitter, const SPARK_WedgeEmitter *wedge, int count,
    float from, float to);
extern int rand(void);

static __inline__ void CopyVec3(VEC3 *d, const VEC3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void AddScaled(VEC3 *v, const VEC3 *dir, float k)
{
    v->x += dir->x * k;
    v->y += dir->y * k;
    v->z += dir->z * k;
}

static __inline__ void ScaleAdd(VEC3 *d, const VEC3 *base, const VEC3 *dir, float k)
{
    d->x = base->x + dir->x * k;
    d->y = base->y + dir->y * k;
    d->z = base->z + dir->z * k;
}

static __inline__ float RandomFloat(void)
{
    return rand() * (1.0f / 2147483648.0f);
}

static __inline__ float RandomRange(float min, float max)
{
    return RandomFloat() * (max - min) + min;
}

void GadgetBotPanel_Update__FP4Mobyf(Moby *self, float dt)
{
    if (self->state->sparking) {
        self->timer -= 1.0f / 25.0f;
        if (self->timer <= 0.0f) {
            SPARK_WedgeEmitter wedge;

            wedge.config = &D_L04_002CCF10;
            CopyVec3(&wedge.forward, (VEC3 *)&self->up);
            VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(&wedge.up, &wedge.left, &wedge.forward);
            ScaleAdd(&wedge.pos, (VEC3 *)&self->pos, (VEC3 *)&self->right, D_L04_002CCF00.x);
            AddScaled(&wedge.pos, (VEC3 *)&self->up, D_L04_002CCF00.y);
            AddScaled(&wedge.pos, (VEC3 *)&self->forward, D_L04_002CCF00.z);
            wedge.yawRange = 0.5235988f;
            wedge.pitchRange = 0.5235988f;
            wedge.minSpeed = 0.05f;
            wedge.maxSpeed = 0.1f;
            wedge.scale = 1.0f;
            wedge.floorHeight = self->pos.y;
            EmitParticles__FiPC18SPARK_WedgeEmitteriff(D_L04_00289CA4, &wedge, 20, 0.0f, 0.0f);
            self->timer = RandomRange(0.5f, 1.0f);
        }
    }
}
