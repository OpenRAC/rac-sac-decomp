/* ICONHORMENU_SeekSelection__FP12tICONHORMENUUiUi -- 532 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks for the next filled cell of a horizontal icon menu in the pressed
 * direction and starts scrolling to it. Returns whether one was found.
 */

typedef struct HUD_BoundingBox16 {
    int left;   /* 0x00 */
    int top;    /* 0x04 */
    int right;  /* 0x08 */
    int bottom; /* 0x0C */
} HUD_BoundingBox16;

typedef struct tICONHORMENUItem {
    char pad_00[0x08];
    int first;  /* 0x08 */
    int second; /* 0x0C */
    int third;  /* 0x10 */
    char pad_14[0x2C];
} tICONHORMENUItem;

typedef struct tICONHORMENU {
    tICONHORMENUItem *items;       /* 0x00 */
    int count;         /* 0x04 */
    unsigned int mode; /* 0x08 */
    int slot;          /* 0x0C */
    int nextSlot;      /* 0x10 */
    int column;        /* 0x14 */
    char pad_18[0x0C];
    float speed;       /* 0x24 */
    float distance;    /* 0x28 */
    float scroll;      /* 0x2C */
    char pad_30[0x98];
    int state;         /* 0xC8 */
} tICONHORMENU;

extern int HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int widget, HUD_BoundingBox16 *box, float time);
extern int GetWidth__17HUD_BoundingBox16(HUD_BoundingBox16 *box);

int ICONHORMENU_SeekSelection__FP12tICONHORMENUUiUi(tICONHORMENU *self, unsigned int pressed, unsigned int held)
{
    HUD_BoundingBox16 box;
    float distance = 0.0f;
    int dir;

    if (pressed & 1) {
        dir = -1;
    } else if (pressed & 2) {
        dir = 1;
    } else {
        dir = 0;
    }

    if (dir != 0) {
        int columnWidth;
        int gapWidth;
        int slot;
        int column;
        int tries;

        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1CF, &box, 0.0f);
        columnWidth = GetWidth__17HUD_BoundingBox16(&box);
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1B4, &box, 0.0f);
        gapWidth = GetWidth__17HUD_BoundingBox16(&box);

        column = self->column;
        slot = self->slot;
        tries = 0;
        do {
            tICONHORMENUItem *item = &self->items[slot];
            int found = 0;

            while (!found) {
                int filled;
                int crosses;

                column += dir;
                if (column < 0) {
                    distance += columnWidth;
                    column = 2 - dir;
                    break;
                }
                if (column >= 3) {
                    distance += columnWidth;
                    column = -dir;
                    break;
                }
                if (column == 0) {
                    filled = item->first;
                } else if (column == 1) {
                    filled = item->second;
                } else {
                    filled = item->third;
                }
                if (filled) {
                    found = 1;
                    if (tries == 0) {
                        crosses = 1;
                    } else {
                        crosses = 0;
                    }
                } else {
                    crosses = 1;
                }
                if (crosses) {
                    distance += columnWidth;
                }
            }

            if (found) {
                self->state = dir > 0 ? 2 : 3;
                self->nextSlot = slot;
                self->column = column;
                self->distance = distance + self->scroll * -dir;
                return 1;
            }

            distance += gapWidth;
            slot += dir;
            if (self->mode < 4) {
                if (slot < 0 || slot >= self->count) {
                    break;
                }
            } else if (slot < 0) {
                slot = self->count - 1;
            } else if (slot >= self->count) {
                slot = 0;
            }
            tries++;
        } while (tries < self->count);
        self->distance = 0.0f;
    }
    return 0;
}
