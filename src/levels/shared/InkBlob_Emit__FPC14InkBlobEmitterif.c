/* InkBlob_Emit__FPC14InkBlobEmitterif -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits a number of particles from an ink blob emitter into the ink blob
 * particle system, starting at age zero.
 */

typedef struct InkBlobEmitter InkBlobEmitter;

extern int D_L01_0026D0D0[4];      /* ink particle and decal system handles */

extern void EmitParticles__FiPC14InkBlobEmitteriff(int system, const InkBlobEmitter *emitter, int count, float age, float step);

void InkBlob_Emit__FPC14InkBlobEmitterif(const InkBlobEmitter *emitter, int count, float step)
{
    EmitParticles__FiPC14InkBlobEmitteriff(D_L01_0026D0D0[0], emitter, count, 0.0f, step);
}
