/* __deregister_frame -- 32 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Deregisters exception frame info and frees the returned object.
 */

extern void *__deregister_frame_info(void *begin);
extern void free(void *ptr);

void __deregister_frame(void *begin)
{
    free(__deregister_frame_info(begin));
}
