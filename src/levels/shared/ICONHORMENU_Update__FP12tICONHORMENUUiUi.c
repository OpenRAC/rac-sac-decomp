/* ICONHORMENU_Update__FP12tICONHORMENUUiUi -- 332 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Advances a horizontal icon menu by one frame: takes input while it rests and
 * scrolls it to the new selection otherwise. Returns whether it is busy.
 */

typedef struct HUD_BoundingBox16 {
    int left;   /* 0x00 */
    int top;    /* 0x04 */
    int right;  /* 0x08 */
    int bottom; /* 0x0C */
} HUD_BoundingBox16;

typedef struct tICONHORMENU {
    void *items;       /* 0x00 */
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
extern int ICONHORMENU_SeekSelection__FP12tICONHORMENUUiUi(tICONHORMENU *self, unsigned int pressed, unsigned int held);

int ICONHORMENU_Update__FP12tICONHORMENUUiUi(tICONHORMENU *self, unsigned int pressed, unsigned int held)
{
    HUD_BoundingBox16 box;
    int width;

    if (self->count == 0) {
        self->state = -2;
    }

    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1CF, &box, 0.0f);
    width = GetWidth__17HUD_BoundingBox16(&box);
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1B4, &box, 0.0f);
    GetWidth__17HUD_BoundingBox16(&box);

    switch (self->state) {
    case -2:
    case -1:
    case 0:
        break;
    case 1:
        ICONHORMENU_SeekSelection__FP12tICONHORMENUUiUi(self, pressed, held);
        break;
    case 3:
        self->scroll += self->speed;
        if (self->scroll > self->distance) {
            self->state = 1;
            self->slot = self->nextSlot;
            self->scroll = (float)(-width * self->column);
        }
        break;
    case 2:
        self->scroll -= self->speed;
        if (self->scroll < -self->distance) {
            self->state = 1;
            self->slot = self->nextSlot;
            self->scroll = (float)(-width * self->column);
        }
        break;
    }
    return self->state != 1;
}
