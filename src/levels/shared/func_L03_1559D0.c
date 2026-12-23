/* func_L03_1559D0 -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Copies a block of parameters: two triples and one value follow the optional
 * scale, the remaining values are copied unchanged.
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

typedef struct Params {
    Triple first;  /* 0x00 */
    Triple second; /* 0x0C */
    float unk_18;
    float unk_1C;
    float unk_20;
    float unk_24;
    float unk_28;
    float unk_2C;
} Params;

extern void func_L03_155980(Triple *in, Scale *scale, Triple *out);

void func_L03_1559D0(Params *in, Scale *scale, Params *out)
{
    func_L03_155980(&in->first, scale, &out->first);
    func_L03_155980(&in->second, scale, &out->second);
    if (scale != 0) {
        out->unk_18 = in->unk_18 * scale->factor;
    } else {
        out->unk_18 = in->unk_18;
    }
    out->unk_1C = in->unk_1C;
    out->unk_20 = in->unk_20;
    out->unk_24 = in->unk_24;
    out->unk_28 = in->unk_28;
    out->unk_2C = in->unk_2C;
}
