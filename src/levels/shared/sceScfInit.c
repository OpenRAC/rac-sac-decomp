/* sceScfInit -- 8 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the hardware check that the other configuration functions use.
 */

extern int func_FE_0D4AC8(void);

void sceScfInit(void)
{
    func_FE_0D4AC8();
}
