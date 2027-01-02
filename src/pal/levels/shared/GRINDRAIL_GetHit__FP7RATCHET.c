/* GRINDRAIL_GetHit__FP7RATCHET -- 124 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Picks the child object of the current rail point, or the default one,
 * reports the hit with it and starts a timer of 50 frames.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/01_pokitaru/LEVEL_01_056D68.c.
 */

extern void func_L03_136AD0(float, char *, void *);

void GRINDRAIL_GetHit__FP7RATCHET(char *state)
{
    void *object;
    char *root = *(char **)(state + 0xD18);
    int index;
    char *table;

    if (root == 0)
        object = 0;
    else {
        index = *(int *)(state + 0xD3C);
        if (index >= 0) {
            table = *(char **)(root + 0x54);
            object = *(void **)(table + (index << 2) + 0x18);
        } else {
            table = *(char **)(root + 0x54);
            object = *(void **)(table + 0x10);
        }
    }
    if (object != 0) {
        func_L03_136AD0(3.0f * (1.0f / 25.0f), state, object);
        *(float *)(state + 0xD4C) = 50.0f;
    }
}
