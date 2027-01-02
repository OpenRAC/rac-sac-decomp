/* ArenaSpiderbotShot_EmitSmoke__FfPC7MATRIX4 -- 176 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Emits the smoke of a shot for one step, in a cone placed by a matrix.
 */

struct MATRIX4;

typedef struct SmokeConeEmitter {
    const struct MATRIX4 *matrix; /* 0x00 */
    float radius; /* 0x04 */
    const void *config; /* 0x08 */
} SmokeConeEmitter;

typedef struct PAR_SystemIdOrGroup {
    int systemId; /* 0x00 */
    void *group; /* 0x04 */
} PAR_SystemIdOrGroup;

extern const char D_L03_002D5F88[];
extern int D_L03_002951C4;
extern float floorf(float x);
extern void EmitParticles__FP19PAR_SystemIdOrGroupPC16SmokeConeEmitteriff(PAR_SystemIdOrGroup *system,
    const SmokeConeEmitter *emitter, int count, float start, float step);

/* Emits what a steady stream gives from an offset to the end of the step. */
static __inline__ void EmitSmokeCone(int systemId, const SmokeConeEmitter *emitter, float offset, float rate, float step)
{
    float none = 0.0f;
    float count = floorf(offset + rate);

    if (count > none) {
        PAR_SystemIdOrGroup system;

        system.systemId = systemId;
        system.group = 0;
        EmitParticles__FP19PAR_SystemIdOrGroupPC16SmokeConeEmitteriff(&system, emitter, (int)count, (1.0f - offset) * step, step);
    }
}

void ArenaSpiderbotShot_EmitSmoke__FfPC7MATRIX4(float offset, const struct MATRIX4 *matrix)
{
    SmokeConeEmitter emitter;

    emitter.radius = 2.0f;
    emitter.config = D_L03_002D5F88;
    emitter.matrix = matrix;
    EmitSmokeCone(D_L03_002951C4, &emitter, offset, 100.0f * (1.0f / 25.0f), 1.0f / (100.0f * (1.0f / 25.0f)));
}
