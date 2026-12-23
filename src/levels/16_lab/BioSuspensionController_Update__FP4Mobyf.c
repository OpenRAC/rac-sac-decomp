/* BioSuspensionController_Update__FP4Mobyf -- 248 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Switches a timed controller on and off once per period and, while it is on, emits
 * four streak particles at random points of its trigger.
 */

struct Trigger;
struct STREAK_Config;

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

typedef struct STREAK_SphereEmitter {
    VEC3 center;                    /* 0x00 */
    float innerRadius;              /* 0x0C */
    float outerRadius;              /* 0x10 */
    const struct STREAK_Config *config; /* 0x14 */
} STREAK_SphereEmitter;

typedef struct TriggerLink {
    struct Trigger *trigger;        /* 0x00 */
} TriggerLink;

typedef struct SuspensionParams {
    unsigned char timed;            /* 0x00 */
    unsigned char emitParticles;    /* 0x01 */
    char pad_02[2];
    float period;                   /* 0x04 */
    TriggerLink area;               /* 0x08 */
} SuspensionParams;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    SuspensionParams *params;       /* 0x54 */
    char pad_58[0x18];
    float timer;                    /* 0x70 */
    char pad_74[2];
    unsigned char drawDistance;     /* 0x76 */
    unsigned char updateDistance;   /* 0x77 */
} Moby;

extern int D_L16_00275CC0;
extern STREAK_SphereEmitter D_L16_00275CF8;

extern void TRIGGER_GetRandomPoint__FPC7TriggerP4VEC4(const struct Trigger *trigger, VEC4 *out);
extern void EmitParticles__FiPC20STREAK_SphereEmitteriff(int system, const STREAK_SphereEmitter *emitter,
                                                         int count, float first, float step);

void BioSuspensionController_Update__FP4Mobyf(Moby *self, float dt)
{
    SuspensionParams *params = self->params;

    if (params->timed) {
        self->timer -= dt;
        if (self->timer <= 0.0f) {
            self->mode = !self->mode;
            self->timer = params->period;
        }
    }
    if (self->mode == 1 && params->emitParticles) {
        int i;

        for (i = 0; i < 4; i++) {
            VEC4 point;

            TRIGGER_GetRandomPoint__FPC7TriggerP4VEC4(params->area.trigger, &point);
            D_L16_00275CF8.center.x = point.x;
            D_L16_00275CF8.center.y = point.y;
            D_L16_00275CF8.center.z = point.z;
            EmitParticles__FiPC20STREAK_SphereEmitteriff(D_L16_00275CC0, &D_L16_00275CF8, 1, 0.0f, 0.0f);
        }
    }
}
