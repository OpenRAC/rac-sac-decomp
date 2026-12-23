/* GAMEMAP_InitMapCompressedData__Fv -- 208 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the two shared map work areas and formats fourteen compressed-map blocks in
 * the shared buffer: a four-byte tag, two size words and a table of 256 byte pairs
 * (0xFF, 0), then reports success.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0A6F58.c.
 */
extern void *memset(void *, int, unsigned int);
extern unsigned char *pGV;
extern unsigned char D_FE_001B2AC0[];

int GAMEMAP_InitMapCompressedData__Fv(void)
{
    unsigned int i;
    unsigned int j;
    unsigned char *p;

    memset(pGV + 0xF700, 0, 0xE);
    memset(D_FE_001B2AC0, 0, 0x8000);
    for (i = 0; i < 14; i++) {
        p = pGV + (i * 0x1000 + 0xF00);
        p[0] = 'R';
        p[1] = 'E';
        p[2] = '0';
        p[3] = '0';
        *(int *)(p + 4) = 0x8000;
        *(int *)(p + 8) = 0x20C;
        p += 12;
        for (j = 0; j < 256; j++) {
            *p++ = 0xFF;
            *p = 0;
            p++;
        }
    }
    return 1;
}
