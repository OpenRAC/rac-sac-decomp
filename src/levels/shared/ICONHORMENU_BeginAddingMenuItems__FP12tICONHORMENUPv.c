/* ICONHORMENU_BeginAddingMenuItems__FP12tICONHORMENUPv -- 176 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the horizontal icon menu and sets up its default layout around the
 * screen centre; an unaligned item buffer marks the menu invalid instead.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0D9248.c.
 */
typedef struct tICONHORMENU {
    void *m_items;              /* 0x00 */
    unsigned char pad_04[4];
    int m_f08;                  /* 0x08 */
    unsigned char pad_0C[0x10];
    int m_f1C;                  /* 0x1C */
    int m_f20;                  /* 0x20 */
    unsigned char pad_24[0x14];
    int m_f38;                  /* 0x38 */
    int m_f3C;                  /* 0x3C */
    int m_f40;                  /* 0x40 */
    int m_f44;                  /* 0x44 */
    unsigned char pad_48[0x80];
    int m_adding;               /* 0xC8 */
    int m_count;                /* 0xCC */
    int m_fD0;                  /* 0xD0 */
    unsigned char pad_D4[4];
    int m_fD8;                  /* 0xD8 */
} tICONHORMENU;

extern void memset(void *ptr, int value, unsigned int size);

int ICONHORMENU_BeginAddingMenuItems__FP12tICONHORMENUPv(tICONHORMENU *self, void *items)
{
    int half;
    int left;
    int right;

    if ((unsigned int)items & 3) {
        self->m_adding = -1;
        return 0;
    }
    memset(self, 0, 0xE0);
    half = self->m_f20 / 2;
    self->m_items = items;
    left = 0xF0 - half;
    right = 0xF0 + half;
    self->m_adding = 0;
    self->m_f38 = left;
    self->m_f40 = right;
    self->m_fD0 = left;
    self->m_fD8 = right;
    self->m_f44 = 0x110;
    self->m_f1C = 8;
    self->m_f20 = 0x20;
    self->m_f3C = 0;
    self->m_count = 0;
    self->m_f08 = 4;
    return 1;
}
