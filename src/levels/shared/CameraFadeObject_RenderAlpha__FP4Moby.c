/* CameraFadeObject_RenderAlpha__FP4Moby -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the object's current mesh at once, with the fade value of the moby.
 */

typedef struct MATRIX4 {
    float m[4][4];                  /* 0x00 */
} MATRIX4;

typedef struct ApeGeomDef ApeGeomDef;

typedef struct MobyForm {
    char pad_00[4];
    ApeGeomDef *mesh;               /* 0x04 */
    char pad_08[0x2C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[0x2F];
    unsigned short drawFlags;       /* 0x74 */
} Moby;

extern void GDEMESH_RenderTieMeshImmediate__FP7MATRIX4P10ApeGeomDefUiUibT4(
    MATRIX4 *matrix, ApeGeomDef *mesh, unsigned int a, unsigned int flags, int b, int c);

void CameraFadeObject_RenderAlpha__FP4Moby(Moby *self)
{
    GDEMESH_RenderTieMeshImmediate__FP7MATRIX4P10ApeGeomDefUiUibT4(
        &self->matrix, self->type->forms[self->form].mesh, 0, ~self->drawFlags, 1, 1);
}
