/* LOADER_RegisterIgnoreDataCB__Fv -- 84 bytes. FE.REL 0x063480 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x22; 2 of 21 words differ.
 * Registration call, loop body and epilogue match. Only the materialisation
 * of the table base differs: retail builds the high half in one register
 * and derives the loop pointer from it with the low-half add, while the
 * compiled code builds both halves in the loop pointer register itself.
 * Mismatch class is register allocation.
 *
 * Registers the ignore-data XML callback with the level-definition loader,
 * then clears a table of 33 ignore-file records (each 0x9C bytes) in a
 * loop.
 *
 * Reopen with the table typed as an array of 0x9C-byte structs and the loop
 * written as a pointer walk over that array with an end pointer, instead of
 * integer casts, so the base address is held as a pointer value first.
 */
typedef struct TiXmlElement TiXmlElement;

extern char D_FE_00124F38[];
extern char s_pIgnoreDataFiles[];

extern int LOADER_IgnoreDataCB__FP12TiXmlElement(TiXmlElement *e);
extern int RegisterFuncHandler__11ApeLevelDefPcPFP12TiXmlElement_bb(const char *name, int (*fn)(TiXmlElement *), int flag);

void LOADER_RegisterIgnoreDataCB__Fv(void)
{
    int cur;
    int end;

    RegisterFuncHandler__11ApeLevelDefPcPFP12TiXmlElement_bb(D_FE_00124F38, LOADER_IgnoreDataCB__FP12TiXmlElement, 0);

    cur = (int)s_pIgnoreDataFiles;
    end = cur + 0x141C;
    do {
        *(char *)(cur + 4) = 0;
        *(int *)cur = 0;
        cur += 0x9C;
    } while (cur < end);
}
