/* func_L03_155980 -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Copies three values, multiplied by the factor of the scale when one is given.
 */

typedef struct Scale {
    float unk_00;
    float factor; /* 0x04 */
} Scale;

typedef struct Triple {
    float unk_00;
    float unk_04;
    float unk_08;
} Triple;

void func_L03_155980(Triple *in, Scale *scale, Triple *out)
{
    if (scale != 0) {
        out->unk_04 = in->unk_04 * scale->factor;
        out->unk_00 = in->unk_00 * scale->factor;
        out->unk_08 = in->unk_08 * scale->factor;
    } else {
        out->unk_04 = in->unk_04;
        out->unk_00 = in->unk_00;
        out->unk_08 = in->unk_08;
    }
}
