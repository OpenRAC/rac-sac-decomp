/* JackCard_SetAllDynaFlags__FP8MobyTypeii -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * For every flagged record in the type's record list, rewrites the halfword
 * at offset 0x0C of the record's dynamic state: the old value is masked with
 * the first argument and the second argument is OR-ed in.
 *
 * Adapted from Size Matters src/levels/18_multiplayer_03/LEVEL_18_15F938.c.
 */

struct DynaState {
    char pad_00[0xC];
    unsigned short flags_0C;   /* 0x0C */
};

struct Rec {
    char pad_00[0x58];
    struct DynaState *dyna_58; /* 0x58 */
    char pad_5C[8];
    unsigned int flags_64;     /* 0x64 */
    char pad_68[0x18];         /* record size 0x80 */
};

struct MobyType {
    char pad_00[0xC];
    struct Rec *recs_0C;       /* 0x0C */
    char pad_10[0x2C];
    int count_3C;              /* 0x3C */
};

void JackCard_SetAllDynaFlags__FP8MobyTypeii(struct MobyType *self, int clear_mask, int set_bits)
{
    struct Rec *base = self->recs_0C;
    struct Rec *rec;
    struct Rec *end = (struct Rec *)((char *)base + (self->count_3C << 7));

    for (rec = base; rec != end; rec++) {
        if ((rec->flags_64 & 1) != 0) {
            rec->dyna_58->flags_0C = (rec->dyna_58->flags_0C & clear_mask) | set_bits;
        }
    }
}
