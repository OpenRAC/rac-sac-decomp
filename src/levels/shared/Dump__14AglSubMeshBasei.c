/* Dump__14AglSubMeshBasei -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prints the fields of a sub-mesh record to the log, one labelled line each.
 */

typedef struct AglSubMeshBase AglSubMeshBase;

extern char D_FE_00128D60[];
extern char D_FE_00128D68[];
extern char D_FE_00128D78[];
extern char D_FE_00128D88[];
extern char D_FE_00128D98[];
extern char D_FE_00128DA8[];
extern char D_FE_00128DB8[];
extern char D_FE_00128378[];

extern void Printf__6ApeLogPCce(const char *fmt, ...);
extern void Printf_NoIndent__6ApeLogPCce(const char *fmt, ...);

void Dump__14AglSubMeshBasei(AglSubMeshBase *self, int indent)
{
    char *p = (char *)self;

    Printf__6ApeLogPCce(D_FE_00128D60);
    Printf_NoIndent__6ApeLogPCce(D_FE_00128D68, *(short *)(p + 0x00));
    Printf_NoIndent__6ApeLogPCce(D_FE_00128D78, *(int *)(p + 0x20));
    Printf_NoIndent__6ApeLogPCce(D_FE_00128D88, *(int *)(p + 0x2C));
    Printf_NoIndent__6ApeLogPCce(D_FE_00128D98, *(int *)(p + 0x10));
    Printf_NoIndent__6ApeLogPCce(D_FE_00128DA8, *(int *)(p + 0x3C));
    Printf_NoIndent__6ApeLogPCce(D_FE_00128DB8, *(int *)(p + 0x14));
    Printf_NoIndent__6ApeLogPCce(D_FE_00128378);
}
