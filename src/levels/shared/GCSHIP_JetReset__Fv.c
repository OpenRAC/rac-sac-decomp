/* GCSHIP_JetReset__Fv -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets the ship's jet effects: each jet gets an identity matrix and is reset
 * from the shared jet config and its own offset.
 */

typedef struct {
    float x, y, z;
} VEC3;

typedef struct {
    VEC3 row[4];
} MATRIX43;

typedef struct {
    MATRIX43 matrix;        /* 0x00 */
    char pad_30[0x30];
    char effect[0x68];      /* 0x60 */
} GCSHIP_Jet;

typedef struct {
    char pad_00[0x60];
    MATRIX43 matrix;        /* 0x60 */
    char pad_90[0x12C];
    GCSHIP_Jet jets[2];     /* 0x1BC */
} GCSHIP_Data;

extern VEC3 D_L24_0025C948[2];
extern GCSHIP_Data D_L24_003A5C34;
extern char D_L24_0035DE68[];
extern void VEC_SetIdentity__FP8MATRIX43(MATRIX43 *matrix);
extern void JET_EffectReset__FP10JET_EffectPC16JET_EffectConfigPC8MATRIX43PC4VEC3T3(void *effect, const void *config, const MATRIX43 *matrix, const VEC3 *offset, const VEC3 *direction);

void GCSHIP_JetReset__Fv(void)
{
    int i;

    for (i = 0; i < 2; i++) {
        VEC_SetIdentity__FP8MATRIX43(&D_L24_003A5C34.jets[i].matrix);
        JET_EffectReset__FP10JET_EffectPC16JET_EffectConfigPC8MATRIX43PC4VEC3T3(D_L24_003A5C34.jets[i].effect, D_L24_0035DE68, &D_L24_003A5C34.matrix, &D_L24_0025C948[i], &D_L24_003A5C34.matrix.row[2]);
    }
}
