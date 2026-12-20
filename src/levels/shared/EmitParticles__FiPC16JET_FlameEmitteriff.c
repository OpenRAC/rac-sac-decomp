/* EmitParticles__FiPC16JET_FlameEmitteriff -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fetches the particle system group for the given index and forwards six
 * keyframe values of the emitter's record to the emit routine.
 */

struct Emitter {
    int f0;
    int f4;
    float *key;
    float t;
};

extern int *PAR_GetSystemGroup__Fi(int index);
extern void func_L10_14DAF8(void *r, void *q, float u, float v, void *p, float *k, float a, float b, float c, float d, float e, float f,
                            float g, float h);

void EmitParticles__FiPC16JET_FlameEmitteriff(int index, struct Emitter *p, void *q, float u, float v)
{
    float *l;
    int *r;

    l = p->key;
    r = PAR_GetSystemGroup__Fi(index);
    func_L10_14DAF8(r, q, u, v, p, p->key + 11, l[0], l[7], l[1], l[8], l[3], l[9], l[5], l[10]);
}
