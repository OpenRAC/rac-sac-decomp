/* Access the measured fields in this object. */

struct ObjectFields {
    unsigned int field0;
};

extern void SetBase__11ApeMemStackPv(int, unsigned int);

void Clear__11ApeMemStack(struct ObjectFields *self)

{
    SetBase__11ApeMemStackPv((int)((unsigned int *)self),self->field0);
    return;
}
