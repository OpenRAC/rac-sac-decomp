/* func_00149528 -- 96 bytes.
 *
 * A function of the boot executable at 0x00149528; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns the sum of the table entries selected by two bit masks: the first mask
 * selects among 22 words, the second among the 26 words that follow.
 */

typedef struct Usage {
    int count[22];
    int event_count[26];    /* 0x58 */
} Usage;

int func_00149528(Usage *usage, unsigned int mask, unsigned int event_mask)
{
    int i, sum = 0;

    for (i = 0; i < 22; i++) {
        if (mask & 1) sum += usage->count[i];
        mask >>= 1;
    }
    for (i = 0; i < 26; i++) {
        if (event_mask & 1) sum += usage->event_count[i];
        event_mask >>= 1;
    }
    return sum;
}
