/* PAUSEMENU_SeekSelection__FP10tPAUSEMENUUi -- 216 bytes. FE.REL 0x0351F8 (31 placements).
 *
 * Not a match under AGENTS.md. Profile gnu-ee-20261015:-O2 -G0. This form
 * links exactly at every placement, but only through a construct the rules
 * do not accept: extra memory access / no-op self assignment; comment with
 * addresses:: self->index = found ? cur : self->index; (reads and rewrites
 * self->index when nothing was found); header line 'LEVEL_01:0x0B9728 --
 * placement copy of FRONTEND_012200.c: placement copy of
 * LEVEL_01_0B9728.c...'. Without it: first difference at body byte 0xA8, 10
 * word(s) differ; object.text is 208 bytes, the body is 216 (retail keeps a
 * conditional-move select and an unconditional store of index before the
 * sound call).
 *
 * Steps the menu's selection index around its ring of items to the next
 * usable one and plays the move sound when the selection changes.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0B9728.c.
 *
 * Reopen with a source form that links exactly without that construct (see
 * the attempts described above).
 */
typedef struct tPAUSEMENUITEM {
    char pad_00[0xCC];
    unsigned char w_cc;     /* 0xCC */
    unsigned char w_cd;     /* 0xCD */
} tPAUSEMENUITEM;

typedef struct tPAUSEMENU {
    tPAUSEMENUITEM **items; /* 0x00 */
    int count;              /* 0x04 */
    int index;              /* 0x08 */
} tPAUSEMENU;

extern void HUDSOUND_Play__F9eHUDSOUND(int sound);

int PAUSEMENU_SeekSelection__FP10tPAUSEMENUUi(tPAUSEMENU *self, unsigned int flags)
{
    int found;
    int cur;
    int step;
    tPAUSEMENUITEM *s;

    found = 0;
    cur = self->index;
    if ((flags & 0xC) || self->items[cur]->w_cc == 0) {
        step = 1;
        if (flags & 0x4) {
            step = -1;
        }
        do {
            cur += step;
            if (cur < 0) {
                cur = self->count - 1;
            }
            if ((unsigned int)cur >= (unsigned int)self->count) {
                cur = 0;
            }
            s = self->items[cur];
            if (s->w_cc) {
                if (s->w_cd) {
                    found = 1;
                }
            }
        } while (cur != self->index && !found);
    }
    self->index = found ? cur : self->index;
    if (found) {
        HUDSOUND_Play__F9eHUDSOUND(8);
    }
    return found;
}
