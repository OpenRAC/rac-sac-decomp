/* ArabRussian_Update__FP4Mobyf -- 904 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the animation state of the character: each mode starts one animation at
 * its own height and then waits for it to finish before returning to idle.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef union AVec3 {
    u128 q;
    struct {
        float x;                /* 0x00 */
        float y;                /* 0x04 */
        float z;                /* 0x08 */
    } v;
} AVec3;

typedef struct ApeObj {
    char pad_00[0x90];
    AVec3 scale;                /* 0x90 */
    unsigned long long unk_A0_0 : 34;   /* 0xA0 */
    unsigned long long scaled : 1;
    unsigned long long unk_A0_35 : 29;
} ApeObj;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[9];
    unsigned char mode;         /* 0x45 */
    unsigned char phase;        /* 0x46 */
    char pad_47[5];
    ApeObj *object;             /* 0x4C */
} Moby;

extern const AVec3 _10AVec3Const$ONE;

extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern void Dirty__6ApeObj(ApeObj *object);

static __inline__ void SetVec(AVec3 *a, float x, float y, float z)
{
    a->v.x = x;
    a->v.y = y;
    a->v.z = z;
}

static __inline__ unsigned char IsNear(float a, float b, float epsilon)
{
    if (!(__builtin_fabsf(a - b) < epsilon))
        return 0;
    return 1;
}

static __inline__ void SetUnitScale(ApeObj *object, unsigned char unit)
{
    object->scaled = !unit;
}

/* Notes whether the scale is anything but one. */
static __inline__ void UpdateUnitScale(ApeObj *object, const AVec3 *a, const AVec3 *b, float epsilon)
{
    SetUnitScale(object, IsNear(a->v.x, b->v.x, epsilon) && IsNear(a->v.y, b->v.y, epsilon)
        && IsNear(a->v.z, b->v.z, epsilon));
}

static __inline__ void SetScale(ApeObj *object, const AVec3 *scale)
{
    object->scale.q = scale->q;
    UpdateUnitScale(object, &object->scale, &_10AVec3Const$ONE, 0.00001f);
    Dirty__6ApeObj(object);
}

void ArabRussian_Update__FP4Mobyf(Moby *self, float dt)
{
    switch (self->mode) {
    case 0:
        self->pos.y = 0.0f;
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1)) {
            if (self->object != 0) {
                AVec3 scale;

                SetVec(&scale, 1.0f, 1.0f, 1.0f);
                SetScale(self->object, &scale);
            }
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 0, 0.125f, 0, 1, 0.0f);
        }
        break;
    case 1:
        self->pos.y = 0.14f;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 1, 0.125f, 0, 1, 0.0f);
        self->mode = 11;
        break;
    case 2:
        self->pos.y = 0.14f;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 2, 0.125f, 0, 1, 0.0f);
        self->mode = 11;
        break;
    case 3:
        self->pos.y = 0.0f;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 3, 0.125f, 0, 1, 0.0f);
        self->mode = 11;
        break;
    case 4:
        self->pos.y = 0.0f;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 4, 0.125f, 0, 1, 0.0f);
        self->mode = 11;
        break;
    case 5:
        self->pos.y = 0.0f;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 5, 0.125f, 0, 1, 0.0f);
        self->mode = 11;
        break;
    case 6:
        self->pos.y = 0.0f;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 6, 0.125f, 0, 1, 0.0f);
        self->mode = 11;
        break;
    case 7:
        self->pos.y = 0.0f;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 10, 0.125f, 0, 1, 0.0f);
        self->mode = 11;
        break;
    case 8:
        if (self->phase == 0) {
            self->pos.y = 0.14f;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 7, 0.125f, 0, 1, 0.0f);
            self->phase = 1;
        } else if (self->phase == 1) {
            if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1)) {
                self->pos.y = 0.14f;
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 8, 0.125f, 0, 1, 0.0f);
                self->phase = 2;
            }
        } else if (self->phase == 2) {
            if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1)) {
                self->pos.y = 0.0f;
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 9, 0.125f, 0, 1, 0.0f);
                self->mode = 11;
            }
        }
        break;
    case 9:
        self->pos.y = 0.0f;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 11, 0.125f, 0, 1, 0.0f);
        self->mode = 11;
        break;
    case 10:
        self->pos.y = 0.0f;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 12, 0.125f, 0, 1, 0.0f);
        self->mode = 11;
        break;
    case 11:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1)) {
            self->mode = 0;
            self->phase = 0;
        }
        break;
    }
}
