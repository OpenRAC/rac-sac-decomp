/* HEALTHUP_ParicleExtravaganza__FP13ParticleTypeC -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lowers the particle's byte at 0x06 by the step at 0x3E, modulo 255, and runs
 * the simple line particle update.
 */

typedef struct ParticleTypeC {
    char pad_00[0x6];
    unsigned char unk_06;       /* 0x06 */
    char pad_07[0x3E - 0x7];
    short unk_3E;               /* 0x3E */
} ParticleTypeC;

extern void SimpleLinePart_Update__FP13ParticleTypeC(ParticleTypeC *particle);

void HEALTHUP_ParicleExtravaganza__FP13ParticleTypeC(ParticleTypeC *particle)
{
    particle->unk_06 = (particle->unk_06 - particle->unk_3E) % 255;
    SimpleLinePart_Update__FP13ParticleTypeC(particle);
}
