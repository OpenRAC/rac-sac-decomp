/* func_0015CFF8 -- 104 bytes.
 *
 * A function of the boot executable at 0x0015CFF8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Reports D_001B7E60 bytes of kind 2 to func_001494C8 for each of the two
 * handles at 0x114 and 0x118 that is set.
 */

typedef struct Thread {
    char pad_000[0x114];
    void *unk_114; /* 0x114 */
    void *unk_118; /* 0x118 */
} Thread;

extern int D_001B7E60;
extern void func_001494C8(void *tracker, int kind, int size);

int func_0015CFF8(Thread *self, void *tracker)
{
    if (self->unk_114) func_001494C8(tracker, 2, D_001B7E60);
    if (self->unk_118) func_001494C8(tracker, 2, D_001B7E60);
    return 0;
}
