/* func_00113C28 -- 96 bytes.
 *
 * A function of the boot executable at 0x00113C28; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Stops the sound library: closes and releases the system object when there is
 * one, then frees the memory block that the library worked in. Both pointers
 * are cleared. The results of the two library calls are not looked at.
 */

extern int func_00139CD0(void *handle);
extern int func_00139168(void *handle);
extern void func_00187828(void *p); /* free */

void func_00113C28(void **system, void **memory)
{
    if (*system != 0) {
        func_00139CD0(*system);
        func_00139168(*system);
        *system = 0;
    }
    if (*memory != 0) {
        func_00187828(*memory);
        *memory = 0;
    }
}
