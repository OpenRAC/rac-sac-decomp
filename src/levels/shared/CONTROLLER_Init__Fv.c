/* CONTROLLER_Init__Fv -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * One-time setup of the controller state: creates the input manager on
 * first use and clears the two controller buffers.
 */

extern void *D_FE_00140C60;
extern char D_FE_00140C68[];
extern int D_FE_00140CA8;
extern char D_FE_00140C88[];

extern void *Create__11ApeInputMgr(void);
extern void *memset(void *dst, int value, unsigned int size);

void CONTROLLER_Init__Fv(void)
{
    if (D_FE_00140C60 == 0) {
        D_FE_00140C60 = Create__11ApeInputMgr();
        memset(D_FE_00140C68, 0, 0x20);
        D_FE_00140CA8 = 0;
        memset(D_FE_00140C88, 0, 0x20);
    }
}
