/* Rotate around the constant Y axis. */

typedef struct AMtx AMtx;
typedef struct AVec3 AVec3;

extern const AVec3 D_FE_229660;          /* _10AVec3Const$UNIT_Y */

extern void MtxFromAxisAngle__5AMathR4AMtxRC5AVec3f(AMtx *self, const AVec3 *axis,
                                                     float angle);

AMtx *CreateYRot__4AMtxf(AMtx *self, float angle)
{
    MtxFromAxisAngle__5AMathR4AMtxRC5AVec3f(self, &D_FE_229660, angle);

    return self;
}
