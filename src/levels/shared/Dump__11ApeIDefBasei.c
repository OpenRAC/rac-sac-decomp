/* Dump__11ApeIDefBasei -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prints two diagnostic lines describing a definition: its id and name,
 * then its id with a second value.
 */

typedef struct ApeIDefBase {
    short id;                    /* 0x00 */
    char pad_02[0x3E];
    char name[0x20];            /* 0x40 */
    int field_60;                /* 0x60 */
    char pad_64[0x4];
    int field_68;                /* 0x68 */
} ApeIDefBase;

extern const char D_FE_00134308[];
extern const char D_FE_00134318[];
extern void Printf_NoIndent__6ApeLogPCce(const char *format, ...);

void Dump__11ApeIDefBasei(ApeIDefBase *self, int unused)
{
    short id = self->id;

    Printf_NoIndent__6ApeLogPCce(D_FE_00134308, self->name, self->field_60);
    Printf_NoIndent__6ApeLogPCce(D_FE_00134318, id, self->field_68);
}
