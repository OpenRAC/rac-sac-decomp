/* Kingpin_PostAnimCallback__FP4Moby -- 956 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs after the animation of the kingpin: builds the view of his head, moves his
 * spotlight along with it, and raises the alarm when he sees the player or hears a sound in his zone.
 * The w of the three axes is stored and never read here.
 * The result of the detection update is dropped.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct Alert_Config {
    char pad_00[0x10];
    float hearingMax;               /* 0x10 */
    float hearingMin;               /* 0x14 */
} Alert_Config;

typedef struct Alert_Data {
    char pad_00[0x10];
    int level;                      /* 0x10 */
} Alert_Data;

typedef struct EffectCallbackManager {
    int unk_00;                     /* 0x00 */
} EffectCallbackManager;

typedef struct Trigger Trigger;

typedef struct AlertZone {
    Trigger *trigger;               /* 0x00 */
} AlertZone;

typedef struct KingpinVars {
    char pad_00[0x78];
    unsigned char canHear;          /* 0x78 */
    char pad_79[3];
    float deafTime;                 /* 0x7C */
    Alert_Data alert;               /* 0x80 */
    char pad_94[0xD];
    unsigned char heardCan;         /* 0xA1 */
    char pad_A2[6];
    VEC3 lightPos;                  /* 0xA8 */
    VEC3 lightDir;                  /* 0xB4 */
    char pad_C0[0x14];
    unsigned int lightColor;        /* 0xD4 */
    char pad_D8[0x24];
    EffectCallbackManager effects;  /* 0xFC */
} KingpinVars;

typedef struct AlertMoby {
    char pad_00[0x54];
    AlertZone *zone;                /* 0x54 */
} AlertMoby;

typedef struct KingpinParams {
    char pad_00[0x10];
    AlertMoby *alertMoby;           /* 0x10 */
} KingpinParams;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x18];
    KingpinParams *params;          /* 0x54 */
    KingpinVars *vars;              /* 0x58 */
} Moby;

extern const VEC3 G_UpVector;
extern const Alert_Config D_L10_002AEB28;

extern float sqrtf(float x);
extern void MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(const Moby *moby, MATRIX4 *out,
                                                            unsigned int bone, int a, int b);
extern void VEC_RotateVec3AroundAxis__FP4VEC3PC4VEC3T0f(VEC3 *out, const VEC3 *in, VEC3 *axis,
                                                        float angle);
extern void Kingpin_UpdateSpotlight__FP4Moby(Moby *self);
extern int Kingpin_CanSeePlayer__FP4Moby(Moby *self);
extern int Kingpin_GetLivingGuardCount__FP4Moby(Moby *self);
extern void Alert_SetAlerted__FP4MobyPC4VEC3(AlertMoby *moby, const VEC3 *point);
extern void Alert_SwitchThreatLevel__FP4MobyT0P10Alert_Data17Alert_ThreatLevelPC4VEC3(
    AlertMoby *moby, Moby *enemy, Alert_Data *data, int level, const VEC3 *point);
extern int Alert_UpdateDetection__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4Ui(
    AlertMoby *moby, Moby *enemy, const Alert_Config *config, Alert_Data *data, const MATRIX4 *view,
    unsigned int flags);
extern int AudioEvent_CheckListener__FPC4VEC3ffP4VEC3UiUi(const VEC3 *listener, float min, float max,
                                                          VEC3 *out, unsigned int a, unsigned int b);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const Trigger *trigger, const VEC3 *point);
extern int Lvl04TrashCan_IsPosNearLastHitCan__FPC4VEC3f(const VEC3 *pos, float distance);
extern void PostAnimCallback__21EffectCallbackManagerP4Moby(EffectCallbackManager *self, Moby *moby);

static __inline__ void Set(VEC4 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void CopyVec3(VEC3 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void CopyVec4(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void Cross(VEC4 *out, const VEC3 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC4 *v)
{
    float len2;
    float inv;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 9.5367431640625e-07f) {
        return;
    }
    inv = 1.0f / sqrtf(len2);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

void Kingpin_PostAnimCallback__FP4Moby(Moby *self)
{
    KingpinParams *params = self->params;
    KingpinVars *vars = self->vars;
    MATRIX4 head;
    MATRIX4 view;

    MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(self, &head, 19, 1, 0);
    Set(&view.forward, head.right.x, 0.0f, head.right.z);
    view.forward.w = 0.0f;
    Normalize(&view.forward);
    Cross(&view.right, &G_UpVector, &view.forward);
    view.right.w = 0.0f;
    Normalize(&view.right);
    Cross(&view.up, (const VEC3 *)&view.forward, &view.right);
    view.up.w = 0.0f;
    CopyVec4(&view.pos, &head.pos);
    CopyVec3(&vars->lightPos, &head.pos);
    VEC_RotateVec3AroundAxis__FP4VEC3PC4VEC3T0f(&vars->lightDir, (const VEC3 *)&view.forward,
                                                (VEC3 *)&view.right, 0.69813174f);
    Kingpin_UpdateSpotlight__FP4Moby(self);
    if (Kingpin_CanSeePlayer__FP4Moby(self)) {
        Alert_SetAlerted__FP4MobyPC4VEC3(params->alertMoby, &self->pos);
        Alert_SwitchThreatLevel__FP4MobyT0P10Alert_Data17Alert_ThreatLevelPC4VEC3(
            params->alertMoby, self, &vars->alert, 3, 0);
    }
    Alert_UpdateDetection__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4Ui(
        params->alertMoby, self, &D_L10_002AEB28, &vars->alert, &view, 0x18);
    if (vars->alert.level == 0 && vars->deafTime <= 0.0f && vars->canHear) {
        VEC3 heard;

        if (Kingpin_GetLivingGuardCount__FP4Moby(self) != 0
            && AudioEvent_CheckListener__FPC4VEC3ffP4VEC3UiUi(
                &self->pos, D_L10_002AEB28.hearingMin, D_L10_002AEB28.hearingMax, &heard, 0x10, 0xCF)
            && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->alertMoby->zone->trigger, &heard)) {
            vars->heardCan = Lvl04TrashCan_IsPosNearLastHitCan__FPC4VEC3f(&heard, 0.1f);
            Alert_SwitchThreatLevel__FP4MobyT0P10Alert_Data17Alert_ThreatLevelPC4VEC3(
                params->alertMoby, self, &vars->alert, 2, &heard);
        }
    }
    if (vars->alert.level == 3)
        vars->lightColor = 0x444444DD;
    else
        vars->lightColor = 0x44444490;
    PostAnimCallback__21EffectCallbackManagerP4Moby(&vars->effects, self);
}
