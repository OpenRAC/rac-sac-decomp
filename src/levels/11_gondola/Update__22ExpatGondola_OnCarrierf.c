/* Update__22ExpatGondola_OnCarrierf -- 696 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Drops the expat from its carrier once a gondola is below it: waits for the
 * carrier, falls with a limited speed, then plays the landing animation.
 */

typedef struct VEC3 {
    float x;                    /* 0x0 */
    float y;                    /* 0x4 */
    float z;                    /* 0x8 */
} VEC3;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;            /* 0x30 */
} MobyType;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x4];
    MobyType *type;             /* 0x40 */
    char pad_44[0x1];
    unsigned char mode;         /* 0x45 */
    char pad_46[0x1E];
    int flags;                  /* 0x64 */
} Moby;

typedef struct CollSurfaceInfo {
    char pad_00[0x10];
    Moby *moby;                 /* 0x10 */
    int kind;                   /* 0x14 */
    char pad_18[0x8];
} CollSurfaceInfo;

typedef struct CarrierData {
    char pad_00[0xC];
    Moby *carrier;              /* 0x0C */
    Moby *gondola;              /* 0x10 */
    unsigned int substate;      /* 0x14 */
    float fallSpeed;            /* 0x18 */
    float field_1C;             /* 0x1C */
    float fallDistance;         /* 0x20 */
    float dropTime;             /* 0x24 */
} CarrierData;

typedef struct StateMachine {
    char pad_00[0xC];
    CarrierData *data;          /* 0x0C */
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct ExpatGondola_OnCarrier {
    char pad_00[0x4];
    StateMachine *machine;      /* 0x04 */
} ExpatGondola_OnCarrier;

extern float D_L11_002F10C4;
extern const VEC3 G_UpVector;

extern int MOBYCOLL_CollideDownRayWithWorldFilterMoby__FPfP15CollSurfaceInfoPC4VEC3fiiP4Moby(float *distance, CollSurfaceInfo *surface, const VEC3 *origin, float length, int category, int mask, Moby *filter);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern void ExpatGondola_LandOnGondola__FP4MobyT0(Moby *moby, Moby *gondola);
extern void GU_DamageBreakables__FPC7MATRIX4ffUi(const Moby *moby, float radius, float height, unsigned int flags);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern void ExpatGondola_Moved__FP4Moby(Moby *moby);

static __inline__ void AddScaledVec3(VEC3 *v, const VEC3 *dir, float scale)
{
    v->x += dir->x * scale;
    v->y += dir->y * scale;
    v->z += dir->z * scale;
}

static __inline__ unsigned char FindSurfaceBelow(float *distance, CollSurfaceInfo *surface, const VEC3 *origin, Moby *filter)
{
    return MOBYCOLL_CollideDownRayWithWorldFilterMoby__FPfP15CollSurfaceInfoPC4VEC3fiiP4Moby(
        distance, surface, origin, origin->y - D_L11_002F10C4, 0x838, 0, filter);
}

void Update__22ExpatGondola_OnCarrierf(ExpatGondola_OnCarrier *self, float dt)
{
    CarrierData *data = self->machine->data;
    Moby *moby = self->machine->moby;
    CollSurfaceInfo surface;
    float distance;
    float remaining;

    switch (data->substate) {
    case 1:
        if (data->carrier->mode == 2) {
            data->dropTime -= dt;
            if (data->dropTime <= 0.0f) {
                if (FindSurfaceBelow(&distance, &surface, &moby->pos, moby)
                    && surface.kind == 2 && surface.moby->type->id == 0xA30B6DFC) {
                    data->substate = 2;
                    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 9, 0.125f, 0, 1, 0.0f);
                    data->field_1C = 0.0f;
                    data->gondola = surface.moby;
                    data->fallDistance = distance;
                }
            }
        }
        break;
    case 2:
        data->fallSpeed += 0.03f;
        if (data->fallSpeed > 0.3f) {
            data->fallSpeed = 0.3f;
        }
        remaining = data->fallDistance;
        data->fallDistance -= data->fallSpeed;
        if (data->fallDistance <= 0.0f) {
            AddScaledVec3(&moby->pos, &G_UpVector, -remaining);
            moby->flags &= ~0x400;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 10, 0.125f, 0, 1, 0.0f);
            ExpatGondola_LandOnGondola__FP4MobyT0(moby, data->gondola);
            data->substate = 3;
        } else {
            AddScaledVec3(&moby->pos, &G_UpVector, -data->fallSpeed);
        }
        GU_DamageBreakables__FPC7MATRIX4ffUi(moby, 0.1f, 0.45f, 0);
        ExpatGondola_Moved__FP4Moby(moby);
        break;
    case 3:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            data->substate = 4;
        }
        break;
    }
}
