/* InkDrip_Emit__FPC14InkDripEmitteri -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits the ink drip particles for the given emitter, using the module's
 * shared particle handle and zero offsets.
 */

struct InkDripEmitter;

extern int D_L01_0026D0DC;
extern void EmitParticles__FiPC14InkDripEmitteriff(int handle, const struct InkDripEmitter *emitter,
                                                   int count, float x, float y);

void InkDrip_Emit__FPC14InkDripEmitteri(const struct InkDripEmitter *emitter, int count)
{
    EmitParticles__FiPC14InkDripEmitteriff(D_L01_0026D0DC, emitter, count, 0.0f, 0.0f);
}
