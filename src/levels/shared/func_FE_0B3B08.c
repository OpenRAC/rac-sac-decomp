/* func_FE_0B3B08 -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Comparison of two queued emitters for the sort: the one with the greatest depth comes
 * first.
 */

typedef struct EmitterEntry {
    char pad_00[0x44];
    float depth;                            /* 0x44 */
} EmitterEntry;

int func_FE_0B3B08(EmitterEntry *const *a, EmitterEntry *const *b)
{
    const EmitterEntry *first = *a;
    const EmitterEntry *second = *b;

    return (int)(second->depth - first->depth);
}
