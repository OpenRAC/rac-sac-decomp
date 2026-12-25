/* Update__25HenchbotGondola_OnCarrierf -- 664 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates a henchbot that rides a carrier: once the carrier is in its mode 2, the delay
 * is over and a gondola lies below, the henchbot falls onto it and changes its animation.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby Moby;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;                /* 0x30 */
} MobyType;

struct Moby {
    char pad_00[0x30];
    VEC3 position;                  /* 0x30 */
    char pad_3C[4];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    char pad_46[0x1E];
    int flags;                      /* 0x64 */
};

typedef struct CollSurfaceInfo {
    VEC3 normal;                    /* 0x00 */
    int pad_0C;
    Moby *moby;                     /* 0x10 */
    int type;                       /* 0x14 */
    int pad_18[2];
} CollSurfaceInfo;

typedef struct OnCarrierData {
    char pad_00[0xC];
    Moby *carrier;                  /* 0x0C */
    Moby *gondola;                  /* 0x10 */
    unsigned int phase;             /* 0x14 */
    float speed;                    /* 0x18 */
    float field_1C;                 /* 0x1C */
    float distance;                 /* 0x20 */
    float delay;                    /* 0x24 */
} OnCarrierData;

typedef struct StateMachine {
    char pad_00[0xC];
    OnCarrierData *data;            /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct HenchbotGondola_OnCarrier {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
} HenchbotGondola_OnCarrier;

extern const VEC3 G_UpVector;
extern float D_L11_002F10C4;

extern int MOBYCOLL_CollideDownRayWithWorldFilterMoby__FPfP15CollSurfaceInfoPC4VEC3fiiP4Moby(
    float *distance, CollSurfaceInfo *surface, const VEC3 *origin, float bottom, int category,
    int mask, Moby *filter);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a,
                                               int b, float start);
extern void GU_DamageBreakables__FPC4VEC3fUi(const VEC3 *pos, float radius, unsigned int flags);
extern void HenchbotGondola_LandOnGondola__FP4MobyT0(Moby *moby, Moby *gondola);
extern void HenchbotGondola_Moved__FP4Moby(Moby *moby);

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ unsigned char CollideDown(float *distance, CollSurfaceInfo *surface,
                                            const VEC3 *origin, float depth, Moby *filter)
{
    return MOBYCOLL_CollideDownRayWithWorldFilterMoby__FPfP15CollSurfaceInfoPC4VEC3fiiP4Moby(
        distance, surface, origin, origin->y - depth, 0x838, 0, filter);
}

void Update__25HenchbotGondola_OnCarrierf(HenchbotGondola_OnCarrier *self, float dt)
{
    OnCarrierData *data = self->machine->data;
    Moby *moby = self->machine->moby;

    switch (data->phase) {
    case 1:
        if (data->carrier->mode == 2) {
            data->delay -= dt;
            if (data->delay <= 0.0f) {
                CollSurfaceInfo surface;
                float distance;

                if (CollideDown(&distance, &surface, &moby->position, D_L11_002F10C4, moby)
                    && surface.type == 2 && surface.moby->type->id == 0xA30B6DFC) {
                    data->phase = 2;
                    data->field_1C = 0.0f;
                    data->gondola = surface.moby;
                    data->distance = distance;
                }
            }
        }
        break;
    case 2: {
        float distance;

        data->speed += 0.03f;
        if (data->speed > 0.3f)
            data->speed = 0.3f;
        distance = data->distance;
        data->distance = distance - data->speed;
        if (data->distance <= 0.0f) {
            AddScaled(&moby->position, &moby->position, &G_UpVector, -distance);
            moby->flags &= ~0x400;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 7, 0.125f, 0, 1, 0.0f);
            HenchbotGondola_LandOnGondola__FP4MobyT0(moby, data->gondola);
            data->phase = 3;
        } else {
            AddScaled(&moby->position, &moby->position, &G_UpVector, -data->speed);
        }
        GU_DamageBreakables__FPC4VEC3fUi(&moby->position, 0.35f, 0);
        HenchbotGondola_Moved__FP4Moby(moby);
        break;
    }
    case 3:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1))
            data->phase = 4;
        break;
    }
}
