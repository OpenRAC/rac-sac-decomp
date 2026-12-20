/* __main -- 32 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the global constructors once.
 */

extern int D_FE_002251A0;
extern void __do_global_ctors(void);

void __main(void)
{
    if (!D_FE_002251A0) {
        D_FE_002251A0 = 1;
        __do_global_ctors();
    }
}
