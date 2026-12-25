/* Dump__12ApeCameraDefi -- 364 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Logs a camera definition: the common part, the field of view and the four
 * rows of the matrix.
 */

typedef struct AVec3 {
    float x, y, z, w;
} AVec3;

typedef struct ApeCameraDef {
    char pad_00[0x70];
    AVec3 matrix[4];                        /* 0x70 */
    float fov;                              /* 0xB0 */
} ApeCameraDef;

extern const char D_FE_001349D8[];
extern const char D_FE_001349E8[];
extern const char D_FE_001349F0[];
extern const char D_FE_00134A00[];
extern const char D_FE_00134A10[];
extern const char D_FE_00134A20[];
extern const char D_FE_001347D0[];
extern void Printf__6ApeLogPCce(const char *format, ...);
extern void Printf_NoIndent__6ApeLogPCce(const char *format, ...);
extern void Dump__11ApeIDefBasei(const ApeCameraDef *self, int indent);

void Dump__12ApeCameraDefi(const ApeCameraDef *self, int indent)
{
    Printf__6ApeLogPCce(D_FE_001349D8);
    Dump__11ApeIDefBasei(self, indent);
    Printf_NoIndent__6ApeLogPCce(D_FE_001349E8, self->fov);
    Printf_NoIndent__6ApeLogPCce(D_FE_001349F0, self->matrix[0].x, self->matrix[0].y, self->matrix[0].z);
    Printf_NoIndent__6ApeLogPCce(D_FE_00134A00, self->matrix[1].x, self->matrix[1].y, self->matrix[1].z);
    Printf_NoIndent__6ApeLogPCce(D_FE_00134A10, self->matrix[2].x, self->matrix[2].y, self->matrix[2].z);
    Printf_NoIndent__6ApeLogPCce(D_FE_00134A20, self->matrix[3].x, self->matrix[3].y, self->matrix[3].z);
    Printf_NoIndent__6ApeLogPCce(D_FE_001347D0);
}
