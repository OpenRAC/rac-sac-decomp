/* CorrectEndianMGDHeader__FR10MGD_Header -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Byte-swaps the part set and the two primitive sets of a model header.
 */

typedef struct MGD_Header {
    int pad_00;                 /* 0x00 */
    void *partSet;              /* 0x04 */
    void *primSet;              /* 0x08 */
    void *primSet2;             /* 0x0C */
} MGD_Header;

extern void ApeEndianSwap__H1Z11MGD_PartSet_RPX01_v(void **);
extern void ApeEndianSwap__H1Z11MGD_PrimSet_RPX01_v(void **);

void CorrectEndianMGDHeader__FR10MGD_Header(MGD_Header *header)
{
    ApeEndianSwap__H1Z11MGD_PartSet_RPX01_v(&header->partSet);
    ApeEndianSwap__H1Z11MGD_PrimSet_RPX01_v(&header->primSet);
    ApeEndianSwap__H1Z11MGD_PrimSet_RPX01_v(&header->primSet2);
}
