/* RatchetShipExhaust_RegisterParticleSystem__Fi10DRAW_Layer17DRAW_ColorKeyMode17DRAW_AlphaKeyMode14DRAW_BloomMode14DRAW_BlendMode -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the material and the particle system of the exhaust of the ship. In one level the unit
 * also holds the function that moves, fades and draws the simple sparks of the next system.
 */

typedef struct { float x, y, z; } VEC3;

/* The view of the frame: the projection matrix, then the culling limits. */
typedef struct DRAW_RenderContext {
    float m[4][4];                          /* 0x00 */
    float view[4][4];                       /* 0x40 */
    char pad_80[0x40];
    VEC3 front;                             /* 0xC0 */
    float limitX;                           /* 0xCC */
    float limitY;                           /* 0xD0 */
    float scaleX;                           /* 0xD4 */
    float scaleY;                           /* 0xD8 */
} DRAW_RenderContext;

/* The size of a texture, in texels. */
typedef struct TexelSize {
    unsigned short width;                   /* 0x00 */
    unsigned short height;                  /* 0x02 */
} TexelSize;

typedef struct PAR_UpdateAndTesselateContext {
    DRAW_RenderContext *render;             /* 0x00 */
    TexelSize size;                         /* 0x04 */
} PAR_UpdateAndTesselateContext;

/* One block of particles; the group itself is the head of the ring. */
typedef struct PAR_Group {
    struct PAR_Group *previous;             /* 0x00 */
    struct PAR_Group *next;                 /* 0x04 */
    void *data;                             /* 0x08 */
    unsigned short first;                   /* 0x0C */
    unsigned short count;                   /* 0x0E */
    unsigned short system;                  /* 0x10 */
} PAR_Group;

/* What a particle system is made of; only the particle module looks inside. */
typedef struct PAR_System {
    int words[8];                           /* 0x00 */
} PAR_System;

typedef void PAR_ClearFunc(PAR_Group *group);
typedef int PAR_UpdateAndTesselateFunc(void *unused, int unusedCount, PAR_Group *group, const PAR_UpdateAndTesselateContext *context);

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer,
    int texture, int zWrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int vertFormat, int primType);

extern void PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(PAR_System *system,
    unsigned int material, PAR_UpdateAndTesselateFunc *update, int size, int first, int kind, PAR_ClearFunc *clear);

extern void PAR_RegisterSystem__FPC10PAR_System(const PAR_System *system);
extern int func_L04_16F270(void *unused, int unusedCount, PAR_Group *group, const PAR_UpdateAndTesselateContext *context);

void RatchetShipExhaust_RegisterParticleSystem__Fi10DRAW_Layer17DRAW_ColorKeyMode17DRAW_AlphaKeyMode14DRAW_BloomMode14DRAW_BlendMode(int texture, int layer, int colorKey, int alphaKey, int bloom, int blend)
{
    PAR_System system;

    PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(&system,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(layer,
            texture, 0, colorKey, alphaKey, 1, bloom, blend, 10, 0),
        func_L04_16F270, 0x44, 0, -1, 0);
    PAR_RegisterSystem__FPC10PAR_System(&system);
}
