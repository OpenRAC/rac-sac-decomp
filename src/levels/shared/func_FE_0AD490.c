/* func_FE_0AD490 -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up the static objects of the memory module when the program starts: no thread owns the memory
 * lock yet. The retail code also counts through four static objects whose constructor is empty.
 */

extern int s_apePs2MemMutex;

void func_FE_0AD490(int construct, int priority)
{
    if (priority == 0xFFFF && construct) {
        int i;

        s_apePs2MemMutex = -1;
        for (i = 3; i != -1; i--) {
        }
    }
}
