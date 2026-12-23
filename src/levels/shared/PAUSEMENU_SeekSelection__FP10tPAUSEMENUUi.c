/* PAUSEMENU_SeekSelection__FP10tPAUSEMENUUi -- 216 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Steps the selection of a menu to the next usable row, forward or backward
 * according to the direction flags, wrapping at both ends. Plays the move
 * sound and returns 1 when a row was found.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/01_pokitaru/LEVEL_01_0B9728.c.
 */

struct Slot {
    char pad0[0xCC];
    unsigned char w_cc;
    unsigned char w_cd;
};

struct Ring {
    struct Slot **items;
    int count;
    int index;
};

extern int HUDSOUND_Play__F9eHUDSOUND(int index);

int PAUSEMENU_SeekSelection__FP10tPAUSEMENUUi(struct Ring *r, int flags)
{
    int found;
    int cur;
    int step;
    struct Slot *s;

    found = 0;
    cur = r->index;
    if ((flags & 0xC) || r->items[cur]->w_cc == 0) {
        step = 1;
        if (flags & 4) {
            step = -1;
        }
        do {
            cur += step;
            if (cur < 0) {
                cur = r->count - 1;
            }
            if ((unsigned int)cur >= (unsigned int)r->count) {
                cur = 0;
            }
            s = r->items[cur];
            if (s->w_cc) {
                if (s->w_cd) {
                    found = 1;
                }
            }
        } while (cur != r->index && !found);
    }
    r->index = found ? cur : r->index;
    if (found) {
        HUDSOUND_Play__F9eHUDSOUND(8);
    }
    return found;
}
