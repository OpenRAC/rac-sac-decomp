/* LEVEL_AddRegion__FP7TriggerUl -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Appends a trigger and a value to the 32-entry level region table when
 * there is room; returns 1 on success and 0 otherwise.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0182C0.c.
 */

struct Trigger;

typedef struct {
    struct Trigger *trigger;    /* 0x00 */
    unsigned char pad_04[4];    /* 0x04 */
    unsigned long value;        /* 0x08 */
} LEVEL_RegionRec;

extern LEVEL_RegionRec D_L01_0024D230[32];
extern int D_L01_0024D430;

int LEVEL_AddRegion__FP7TriggerUl(struct Trigger *trigger, unsigned long value)
{
    int n;

    if (trigger == 0) {
        return 0;
    }
    n = D_L01_0024D430;
    if ((unsigned int)n < 32) {
        D_L01_0024D230[n].value = value;
        D_L01_0024D230[n].trigger = trigger;
        D_L01_0024D430 = n + 1;
        return 1;
    }
    return 0;
}
