/* SCUS_976.23 0x00107CA0, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x00107CA0 (100 bytes linked). Recheck accesses
 * and their order before retrying.
 */

typedef struct Obj_00107CA0 Obj_00107CA0;

struct Obj_00107CA0 {
    char pad_000[0x30];
    float v[4];
};

extern void func_107BC0(Obj_00107CA0 *self);

void func_00107CA0(Obj_00107CA0 *self)
{
    float saved[4];

    saved[0] = self->v[0];
    saved[1] = self->v[1];
    saved[2] = self->v[2];
    saved[3] = self->v[3];
    func_107BC0(self);
    self->v[0] = saved[0];
    self->v[1] = saved[1];
    self->v[2] = saved[2];
    self->v[3] = saved[3];
}
