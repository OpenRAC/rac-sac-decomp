/* sceScfGetLanguage -- 96 bytes. FE.REL 0x0D4B08 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x1E; 2 of 24 words differ.
 * Only the register holding the upper address of the stored byte differs:
 * the attempt puts it in one register and the retail in another, which
 * changes the lui and the following byte load. Everything else, including
 * the double config read, matches. Mismatch class: register allocation.
 *
 * Reads the OSD configuration and returns the language code: a stored byte
 * if a preliminary check is nonzero, else the language field if its
 * presence bits are set, else a single fallback bit.
 *
 * Reopen with the stored byte read via a separate temporary or the check
 * and config read arranged differently (for example a single combined
 * return expression), looking for a form that changes which register
 * receives the address.
 */
extern int GetOsdConfigParam(unsigned int *param);
extern int func_FE_0D4AC8(void);
extern unsigned char D_FE_0010C60C;

int sceScfGetLanguage(void)
{
    unsigned int param;

    GetOsdConfigParam(&param);
    if (func_FE_0D4AC8()) {
        return D_FE_0010C60C;
    }
    GetOsdConfigParam(&param);
    if ((param >> 13) & 7) {
        return (param >> 16) & 0x1F;
    }
    return (param >> 4) & 1;
}
