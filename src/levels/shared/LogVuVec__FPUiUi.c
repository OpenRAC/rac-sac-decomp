/* LogVuVec__FPUiUi -- 184 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Logs a list of four-word vectors, one line per word group, then a
 * closing line.
 */

extern void Printf__6ApeLogPCce(const char *fmt, ...);
extern char D_FE_0012B858[];
extern char D_FE_0012B860[];
extern char D_FE_0012B868[];
extern char D_FE_0012B878[];

void LogVuVec__FPUiUi(unsigned int *vec, unsigned int count)
{
    unsigned int i;

    for (i = 0; i < count; i++) {
        Printf__6ApeLogPCce(D_FE_0012B858, vec[0]);
        Printf__6ApeLogPCce(D_FE_0012B860, vec[1]);
        Printf__6ApeLogPCce(D_FE_0012B860, vec[2]);
        Printf__6ApeLogPCce(D_FE_0012B868, vec[3]);
        vec += 4;
    }
    Printf__6ApeLogPCce(D_FE_0012B878);
}
