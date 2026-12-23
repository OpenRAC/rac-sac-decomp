/* InkBlob_Emit__FPC18InkBlobConeEmitterif -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits a number of particles from an ink blob cone emitter into the ink blob
 * particle system, starting at age zero.
 */

typedef struct InkBlobConeEmitter InkBlobConeEmitter;

extern int D_L01_0026D0D0[4];      /* ink particle and decal system handles */

extern void EmitParticles__FiPC18InkBlobConeEmitteriff(int system, const InkBlobConeEmitter *emitter, int count, float age, float step);

void InkBlob_Emit__FPC18InkBlobConeEmitterif(const InkBlobConeEmitter *emitter, int count, float step)
{
    EmitParticles__FiPC18InkBlobConeEmitteriff(D_L01_0026D0D0[0], emitter, count, 0.0f, step);
}
