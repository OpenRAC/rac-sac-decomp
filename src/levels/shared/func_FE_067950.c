/* func_FE_067950 -- 24 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears five words of an object; its first word is left alone.
 */

typedef struct Object {
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0C;
    int unk_10;
    int unk_14;
} Object;

void func_FE_067950(Object *self)
{
    self->unk_04 = 0;
    self->unk_10 = 0;
    self->unk_14 = 0;
    self->unk_0C = 0;
    self->unk_08 = 0;
}
