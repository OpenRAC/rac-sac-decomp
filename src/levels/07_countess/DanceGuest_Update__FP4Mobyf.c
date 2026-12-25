/* DanceGuest_Update__FP4Mobyf -- 568 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns a guest to its idle animation once the attack or the clapping is done,
 * the latter from a random point on, and turns guests of the first kind to the
 * player.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct GuestParams {
    int type;                       /* 0x00 */
} GuestParams;

typedef struct MobyForm {
    char pad_00[0x20];
    unsigned int hash;              /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    char pad_00[0x4];
    MobyForm *forms;                /* 0x04 */
} MobyType;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    GuestParams *params;            /* 0x54 */
} Moby;

extern Moby *g_pActivePlayer;

extern int rand(void);
extern float sqrtf(float x);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern float MOBY_GetMobyAnimDuration__FPC4MobyUi(const Moby *moby, unsigned int anim);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * ((float)rand() * (1.0f / 2147483648.0f));
}

static __inline__ void SubtractXZ(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->z = a->z - b->z;
}

/* Gives a flat vector the wanted length. */
static __inline__ void SetLengthXZ(VEC4 *v, float length)
{
    float scale = v->x * v->x + v->z * v->z;

    if (!(scale < 9.53674316e-07f)) {
        scale = sqrtf(scale);
        scale = length / scale;
        v->x = scale * v->x;
        v->z = scale * v->z;
    }
}

void DanceGuest_Update__FP4Mobyf(Moby *self, float dt)
{
    GuestParams *params = self->params;

    if (self->mode == 1) {
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1)) {
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 1, 0.125f, 0, 1, 0.0f);
            self->mode = 0;
        }
    } else if (self->mode == 2) {
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1)) {
            if (self->type->forms[self->form].hash == 0xFF05D552) {
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 2, 0.125f, 1, 1,
                    RandomRange(0.0f, MOBY_GetMobyAnimDuration__FPC4MobyUi(self, 2)));
            } else {
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 0, 0.125f, 1, 1,
                    RandomRange(0.0f, MOBY_GetMobyAnimDuration__FPC4MobyUi(self, 0)));
            }
            self->mode = 0;
        }
    }
    if (params->type == 0) {
        SubtractXZ(&self->forward, &g_pActivePlayer->pos, &self->pos);
        SetLengthXZ(&self->forward, 1.0f);
        self->right.x = self->forward.z;
        self->right.z = -self->forward.x;
    }
}
