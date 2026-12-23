/* SludgeArmor_EmitSmoke__FfPC7MATRIX4 -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits the given number of smoke particles in a circle around a transform.
 */

typedef struct SmokeCircleEmitter {
    const void *transform;          /* 0x00 */
    float angle;                    /* 0x04 */
    float radius;                   /* 0x08 */
    const void *config;             /* 0x0C */
} SmokeCircleEmitter;

typedef struct PAR_SystemIdOrGroup {
    int system;                     /* 0x00 */
    void *group;                    /* 0x04 */
} PAR_SystemIdOrGroup;

extern int D_L03_00297520;
extern char D_L03_002D8E78[];
extern void EmitParticles__FP19PAR_SystemIdOrGroupPC18SmokeCircleEmitteriff(PAR_SystemIdOrGroup *target, const SmokeCircleEmitter *emitter, int count, float a, float b);

static __inline__ void Emit(PAR_SystemIdOrGroup *target, const SmokeCircleEmitter *emitter, int count)
{
    EmitParticles__FP19PAR_SystemIdOrGroupPC18SmokeCircleEmitteriff(target, emitter, count, 0.0f, 0.0f);
}

void SludgeArmor_EmitSmoke__FfPC7MATRIX4(float count, const void *transform)
{
    SmokeCircleEmitter emitter;
    PAR_SystemIdOrGroup target;

    emitter.transform = transform;
    emitter.angle = 0.0872664675f;
    emitter.config = D_L03_002D8E78;
    emitter.radius = 0.25f;
    target.system = D_L03_00297520;
    target.group = 0;
    Emit(&target, &emitter, (int)count);
}
