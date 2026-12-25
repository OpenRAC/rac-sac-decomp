/* func_0011DE40 -- 64 bytes.
 *
 * A function of the boot executable at 0x0011DE40; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Background sound callback of a movie. Hands the decoded sound of every track
 * to its output device when the movie has tracks, then stores the token of
 * this call in the word before the callback record.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EA7450.c.
 */

struct Bink {
    unsigned char fields00[0x2E8];
    unsigned int sound_count;
    unsigned char fields2ec[0x50];
    int sound_token;
    unsigned char sound_callback[0x40];
};

extern void func_00119488(struct Bink *bink);

void func_0011DE40(void *state, int token)
{
    struct Bink *bink = (struct Bink *)((unsigned char *)state - 0x340);

    if (bink->sound_count)
        func_00119488(bink);
    bink->sound_token = token;
}
