/* GetUsrData__Fi -- 208 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_1325B0.c (commit 3470a58cb).
 */

typedef struct {
    int *table;
    char pad04[4];
    unsigned char b08;
    char pad09[3];
    unsigned char b0C;
    char pad0D[3];
    int count;
    unsigned char wide;
    unsigned char ready;
} Reg;

extern Reg G_MainLocDbase;
extern int LOCDBASE_IsThisLanguageInitialized__FP14tLOCDBASE_DATAUc(Reg *r, int a);

int GetUsrData__Fi(int key)
{
    int *p;
    unsigned int i;

    if (G_MainLocDbase.ready == 0) {
        return 0;
    }
    if (key == 0) {
        return 0;
    }
    if (G_MainLocDbase.count == 0) {
        return 0;
    }
    if (G_MainLocDbase.b08 == 0) {
        return 0;
    }
    if (LOCDBASE_IsThisLanguageInitialized__FP14tLOCDBASE_DATAUc(&G_MainLocDbase, G_MainLocDbase.b0C) == 0) {
        return 0;
    }
    p = G_MainLocDbase.table;
    if (G_MainLocDbase.wide != 0) {
        p = p + 1;
    }
    for (i = 0; i < G_MainLocDbase.count; i++) {
        if (p[0] == key) {
            return p[2];
        }
        p += 3;
        if (G_MainLocDbase.wide != 0) {
            p += 1;
        }
    }
    return 0;
}
