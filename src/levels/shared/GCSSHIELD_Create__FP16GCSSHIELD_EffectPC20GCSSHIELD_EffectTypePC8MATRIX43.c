/* GCSSHIELD_Create__FP16GCSSHIELD_EffectPC20GCSSHIELD_EffectTypePC8MATRIX43 -- 308 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Seeds the two spark groups of a shield effect with random offsets, creates
 * each group from the effect type's table, then seeds the shared parameters.
 *
 * Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_12A020.c.
 */
typedef struct GCSSHIELD_Rec {
    float r;            /* 0x00 */
    char sub[0x30];     /* 0x04 */
} GCSSHIELD_Rec;

typedef struct GCSSHIELD_Effect {
    GCSSHIELD_Rec recs[2];  /* 0x00 .. 0x68 */
    float f68;              /* 0x68 */
    float f6C;              /* 0x6C */
    float f70;              /* 0x70 */
    float f74;              /* 0x74 */
    float f78;              /* 0x78 (written as an integer zero) */
    float f7C;              /* 0x7C */
    int   f80;              /* 0x80 */
} GCSSHIELD_Effect;

typedef struct GCSSHIELD_EffectType {
    char *table_00;         /* 0x00 */
} GCSSHIELD_EffectType;

extern int rand(void);
extern void GCSSHIELD_SparkCreateGroup__FP20GCSSHIELD_SparkGroupPC28GCSSHIELD_SparkEmitterConfigPC8MATRIX43(void *, const void *, const void *);

void GCSSHIELD_Create__FP16GCSSHIELD_EffectPC20GCSSHIELD_EffectTypePC8MATRIX43(GCSSHIELD_Effect *self, const GCSSHIELD_EffectType *type, const void *m)
{
    GCSSHIELD_Rec *r;
    GCSSHIELD_Rec *end;
    char *sub;
    int off;

    r = self->recs;
    sub = (char *)self + 4;
    end = (GCSSHIELD_Rec *)&self->f68;
    off = 8;
    do {
        r->r = (float)rand() * 4.6566128730773926e-10f;
        GCSSHIELD_SparkCreateGroup__FP20GCSSHIELD_SparkGroupPC28GCSSHIELD_SparkEmitterConfigPC8MATRIX43(sub, type->table_00 + off + 0x14, m);
        sub += 0x34;
        off += 0xBC;
        r++;
    } while (r < end);
    self->f68 = (float)rand() * 4.6566128730773926e-10f;
    self->f6C = (float)rand() * 4.6566128730773926e-10f;
    self->f70 = (float)rand() * 4.6566128730773926e-10f;
    self->f74 = 1.0f;
    self->f78 = 0.0f;
    self->f7C = 1.0f;
    self->f80 = 0;
}
