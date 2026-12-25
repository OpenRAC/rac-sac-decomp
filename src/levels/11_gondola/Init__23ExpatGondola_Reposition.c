/* Init__23ExpatGondola_Reposition -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks at random the side to which the expat moves first.
 */

typedef struct ExpatGondola_Reposition {
    char pad_00[0xC];
    unsigned char side;             /* 0x0C */
} ExpatGondola_Reposition;

extern int rand(void);

void Init__23ExpatGondola_Reposition(ExpatGondola_Reposition *self)
{
    self->side = rand() & 1;
}
