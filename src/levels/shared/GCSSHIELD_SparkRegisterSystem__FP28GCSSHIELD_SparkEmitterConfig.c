/* GCSSHIELD_SparkRegisterSystem__FP28GCSSHIELD_SparkEmitterConfig -- 432 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the particle system of the shield sparks and fills the table of the
 * texture parts a spark can show: four cells, each in its four mirrored forms.
 */

typedef struct PAR_System {
    int words[8];
} PAR_System;

typedef struct GCSSHIELD_SparkEmitterConfig {
    unsigned int material;                  /* 0x00 */
    int texture;                            /* 0x04 */
    char pad_08[0x30];
    int columns;                            /* 0x38 */
    int rows;                               /* 0x3C */
    int system;                             /* 0x40 */
    char pad_44[0x24];
    unsigned int frames[16];                /* 0x68 */
} GCSSHIELD_SparkEmitterConfig;

extern int g_ParticleTextureHandles[];
extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);
extern unsigned int DRAW_SetMaterialVertFormat__FUi15DRAW_VertFormat(unsigned int material, int format);
extern unsigned int DRAW_SetMaterialPrimType__FUi13DRAW_PrimType(unsigned int material, int prim);
extern void PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(
    PAR_System *system, unsigned int material, void (*update)(void), int size, int first, int second, void (*only)(void));
extern int PAR_RegisterSystem__FPC10PAR_System(const PAR_System *system);
extern unsigned int PAR_GetSystemMaterial__Fi(int system);
extern void DRAW_GetTextureSize__FPiT0i(int *width, int *height, int texture);
extern void GCSSHIELD_SparkUpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext(void);

/* One corner of a cell, and the two corners of a card in one word. */
#define CORNER(column, row) (cellWidth * (column) | (cellHeight * (row)) << 16)
#define FRAME(corner0, corner1) ((corner0) | (corner1) << 2)

void GCSSHIELD_SparkRegisterSystem__FP28GCSSHIELD_SparkEmitterConfig(GCSSHIELD_SparkEmitterConfig *self)
{
    PAR_System system;
    int width;
    int height;
    int cellWidth;
    int cellHeight;

    self->material = DRAW_SetMaterialTexHandle__FUii(self->material, g_ParticleTextureHandles[self->texture]);
    self->material = DRAW_SetMaterialVertFormat__FUi15DRAW_VertFormat(self->material, 10);
    self->material = DRAW_SetMaterialPrimType__FUi13DRAW_PrimType(self->material, 2);
    PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(
        &system, self->material, GCSSHIELD_SparkUpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext,
        0x28, 0, -1, 0);
    self->system = PAR_RegisterSystem__FPC10PAR_System(&system);
    DRAW_GetTextureSize__FPiT0i(&width, &height, PAR_GetSystemMaterial__Fi(self->system) >> 20);
    cellWidth = width / self->columns;
    cellHeight = height / self->rows;
    self->frames[0] = FRAME(CORNER(0, 0), CORNER(1, 1));
    self->frames[1] = FRAME(CORNER(0, 1), CORNER(1, 0));
    self->frames[2] = FRAME(CORNER(1, 0), CORNER(0, 1));
    self->frames[3] = FRAME(CORNER(1, 1), CORNER(0, 0));
    self->frames[4] = FRAME(CORNER(0, 1), CORNER(1, 2));
    self->frames[5] = FRAME(CORNER(0, 2), CORNER(1, 1));
    self->frames[6] = FRAME(CORNER(1, 1), CORNER(0, 2));
    self->frames[7] = FRAME(CORNER(1, 2), CORNER(0, 1));
    self->frames[8] = FRAME(CORNER(1, 0), CORNER(2, 1));
    self->frames[9] = FRAME(CORNER(1, 1), CORNER(2, 0));
    self->frames[10] = FRAME(CORNER(2, 0), CORNER(1, 1));
    self->frames[11] = FRAME(CORNER(2, 1), CORNER(1, 0));
    self->frames[12] = FRAME(CORNER(1, 1), CORNER(2, 2));
    self->frames[13] = FRAME(CORNER(1, 2), CORNER(2, 1));
    self->frames[14] = FRAME(CORNER(2, 1), CORNER(1, 2));
    self->frames[15] = FRAME(CORNER(2, 2), CORNER(1, 1));
}
