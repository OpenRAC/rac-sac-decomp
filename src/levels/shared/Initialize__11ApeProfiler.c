/* Initialize__11ApeProfiler -- 32 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the profiler and reports success.
 */

extern void Reset__11ApeProfiler(void);

int Initialize__11ApeProfiler(void)
{
    Reset__11ApeProfiler();
    return 1;
}
