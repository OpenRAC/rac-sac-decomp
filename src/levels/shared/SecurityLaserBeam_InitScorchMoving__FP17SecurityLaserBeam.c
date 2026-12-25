/* SecurityLaserBeam_InitScorchMoving__FP17SecurityLaserBeam -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the ribbon that shows the scorch trail of a moving beam.
 */

typedef struct RIBBON_LinearGroup {
    struct RIBBON_LinearGroup *next;    /* 0x00 */
    struct RIBBON_LinearGroup *prev;    /* 0x04 */
} RIBBON_LinearGroup;

typedef struct RIBBON_LinearSettings RIBBON_LinearSettings;

typedef struct SecurityLaserBeam {
    char pad_00[0xF8];
    RIBBON_LinearGroup scorch;  /* 0xF8 */
} SecurityLaserBeam;

extern int D_L01_0026CEF8;
extern RIBBON_LinearSettings D_L01_002AEBD0;
extern void RIBBON_CreateLinearRibbonGroup__FP18RIBBON_LinearGroupiPC21RIBBON_LinearSettings(RIBBON_LinearGroup *group, int capacity, const RIBBON_LinearSettings *settings);

void SecurityLaserBeam_InitScorchMoving__FP17SecurityLaserBeam(SecurityLaserBeam *self)
{
    RIBBON_CreateLinearRibbonGroup__FP18RIBBON_LinearGroupiPC21RIBBON_LinearSettings(&self->scorch, D_L01_0026CEF8, &D_L01_002AEBD0);
}
