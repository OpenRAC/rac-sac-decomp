/* Dump__C7ApeBonei -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Writes a debug dump of a bone: its name and index, its matrix, and its
 * short field at 0x64, framed by fixed headings.
 */

struct AMtx;

struct ApeBoneData {
    char pad_00[0x40];          /* 0x00 matrix, dumped in place */
    int index40;                /* 0x40 */
    char name44[1];             /* 0x44 name text, runs to the next field */
    char pad_45[0x1F];          /* 0x45 */
    short field64;              /* 0x64 */
};

struct ApeBone {
    struct ApeBoneData *data;   /* 0x00 */
};

extern char D_FE_00135080[];
extern char D_FE_00135090[];
extern char D_FE_00135098[];
extern char D_FE_001347D0[];
extern void Printf__6ApeLogPCce(const char *fmt, ...);
extern void Printf_NoIndent__6ApeLogPCce(const char *fmt, ...);
extern void Dump__C4AMtx(const struct AMtx *self);

void Dump__C7ApeBonei(const struct ApeBone *self, int unused)
{
    Printf__6ApeLogPCce(D_FE_00135080, self->data->name44, self->data->index40);
    Printf_NoIndent__6ApeLogPCce(D_FE_00135090);
    Dump__C4AMtx((const struct AMtx *)self->data);
    Printf_NoIndent__6ApeLogPCce(D_FE_00135098, self->data->field64);
    Printf_NoIndent__6ApeLogPCce(D_FE_001347D0);
}
