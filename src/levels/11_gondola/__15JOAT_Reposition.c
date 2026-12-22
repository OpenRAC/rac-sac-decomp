/* __15JOAT_Reposition -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the state in which Jack of All Trades looks for a better place.
 */

typedef struct JOAT_Reposition {
    void *next;                     /* 0x00 */
    void *brain;                    /* 0x04 */
    const void *vtable;             /* 0x08 */
    unsigned char enabled;          /* 0x0C */
} JOAT_Reposition;

extern const char D_L11_0029C640[];

JOAT_Reposition *__15JOAT_Reposition(JOAT_Reposition *self)
{
    self->vtable = D_L11_0029C640;
    self->enabled = 1;
    self->next = 0;
    self->brain = 0;
    return self;
}
