/* Initialize the object and its observed fields. */

struct Object {
    unsigned char reserved0[0xC];
    const void *fieldC;
    unsigned char reserved10[0x3C];
    unsigned int field4C;
    unsigned int field50;
    unsigned int field54;
};

extern const unsigned char D_FE_10E408[];
extern void * __14AglSubMeshBase(void *);

struct Object *__10AglSubMesh(struct Object *self)
{
    __14AglSubMeshBase(self);
    self->field4C = 0;
    self->fieldC = D_FE_10E408;
    self->field50 = 0;
    self->field54 = 0;
    return self;
}
