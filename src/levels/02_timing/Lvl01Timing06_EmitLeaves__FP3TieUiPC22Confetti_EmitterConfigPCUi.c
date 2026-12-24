/* Lvl01Timing06_EmitLeaves__FP3TieUiPC22Confetti_EmitterConfigPCUi -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits leaf particles from a small sphere one unit above the plant.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;


typedef struct Tie {
    char pad_00[0x30];
    VEC3 pos;               /* 0x30 */
} Tie;

struct Confetti_EmitterConfig;

typedef struct Confetti_SphereEmitter {
    VEC3 pos;               /* 0x00 */
    float radius;           /* 0x0C */
    float unk_10;           /* 0x10 */
    const struct Confetti_EmitterConfig *config; /* 0x14 */
    const unsigned int *colors; /* 0x18 */
    int numColors;          /* 0x1C */
} Confetti_SphereEmitter;

extern int D_L02_00348A20;
extern void EmitParticles__FiPC22Confetti_SphereEmitteriff(int system, const Confetti_SphereEmitter *emitter, int count, float from, float to);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void Lvl01Timing06_EmitLeaves__FP3TieUiPC22Confetti_EmitterConfigPCUi(Tie *plant, unsigned int count, const struct Confetti_EmitterConfig *config, const unsigned int *colors)
{
    Confetti_SphereEmitter emitter;

    Copy(&emitter.pos, &plant->pos);
    emitter.pos.y += 1.0f;
    emitter.unk_10 = 0.4f;
    emitter.radius = 0.4f;
    emitter.config = config;
    emitter.colors = colors;
    emitter.numColors = 1;
    EmitParticles__FiPC22Confetti_SphereEmitteriff(D_L02_00348A20, &emitter, count, 0.0f, 0.0f);
}
