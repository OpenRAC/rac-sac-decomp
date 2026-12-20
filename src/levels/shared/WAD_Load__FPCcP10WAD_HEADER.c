/* WAD_Load__FPCcP10WAD_HEADER -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Loads a WAD file through the internal loader, retrying while it reports
 * not-ready unless the global streaming flag is set. Returns 1 when loaded
 * and 0 when the retry was abandoned.
 */
extern int func_FE_062908(const char *name, void **header, int zero, int one);
extern void *g_pMcpGlobals;

int WAD_Load__FPCcP10WAD_HEADER(const char *name, void *header)
{
    int r;

    for (;;) {
        r = func_FE_062908(name, &header, 0, 1);
        if (r != 0) {
            break;
        }
        if (((unsigned char *)g_pMcpGlobals)[0x2C] != 0) {
            return 0;
        }
    }
    return 1;
}
