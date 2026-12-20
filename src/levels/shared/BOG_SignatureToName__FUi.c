/* BOG_SignatureToName__FUi -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Formats a signature into the next slot of a seven-slot ring of 16-byte
 * name buffers and returns that slot. The ring cursor advances and wraps
 * back to zero after slot six.
 */

extern char D_FE_001BF400[];
extern unsigned int D_FE_001086AC;
extern char D_FE_00124A28[];
extern int sprintf(char *, const char *, ...);

char *BOG_SignatureToName__FUi(unsigned int signature)
{
    char *name = D_FE_001BF400 + (D_FE_001086AC << 4);

    sprintf(name, D_FE_00124A28, signature);
    D_FE_001086AC = (D_FE_001086AC > 6) ? 0 : D_FE_001086AC + 1;
    return name;
}
