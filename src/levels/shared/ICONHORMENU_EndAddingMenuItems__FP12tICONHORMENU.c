/* ICONHORMENU_EndAddingMenuItems__FP12tICONHORMENU -- 244 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Closes an icon menu after its items were added: picks the initial middle
 * slot, classifies that slot's entry, and stores a negated scaled width.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0D9488.c.
 */

typedef struct tICONHORMENU tICONHORMENU;
typedef struct tICONHORMENUITEM tICONHORMENUITEM;

struct tICONHORMENUITEM {
    char pad_00[8];
    int m_f08;                  /* 0x08 */
    int m_f0C;                  /* 0x0C */
    int m_f10;                  /* 0x10 */
    char pad_14[0x2C];
};

struct tICONHORMENU {
    tICONHORMENUITEM *m_items;  /* 0x00 */
    unsigned int m_lo;          /* 0x04 */
    unsigned int m_hi;          /* 0x08 */
    int m_slot;                 /* 0x0C */
    unsigned char m_pad_010[4];
    unsigned int m_kind;        /* 0x14 */
    unsigned char m_pad_018[0x10];
    unsigned int m_z28;         /* 0x28 */
    float m_f2c;                /* 0x2C */
    unsigned char m_pad_030[0x98];
    unsigned int m_adding;      /* 0xC8 */
    unsigned int m_count;       /* 0xCC */
};

extern unsigned int ICONHORMENU_GetInitialMiddleSlot__FP12tICONHORMENU(tICONHORMENU *self);
extern void HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int id, void *box, float scale);
extern int GetWidth__17HUD_BoundingBox16(int *box);

int ICONHORMENU_EndAddingMenuItems__FP12tICONHORMENU(tICONHORMENU *self)
{
    char box[0x10];
    tICONHORMENUITEM *node;
    unsigned int width;

    self->m_adding = 1;
    self->m_lo = self->m_count;
    if (self->m_count < self->m_hi) {
        self->m_hi = self->m_count;
    }
    self->m_slot = ICONHORMENU_GetInitialMiddleSlot__FP12tICONHORMENU(self);
    node = &self->m_items[self->m_slot];
    if (node->m_f08 != 0) {
        self->m_kind = 0;
    } else if (node->m_f0C != 0) {
        self->m_kind = 1;
    } else if (node->m_f10 != 0) {
        self->m_kind = 2;
    }
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1CF, box, 0.0f);
    width = GetWidth__17HUD_BoundingBox16((int *)box);
    self->m_f2c = -(float)(self->m_kind * width);
    self->m_z28 = 0;
    return 1;
}
