/* Rotate around the constant X axis. */

typedef struct AMtx AMtx;
typedef struct AVec3 AVec3;

extern const AVec3 D_FE_229650;          /* _10AVec3Const$UNIT_X */

extern void MtxFromAxisAngle__5AMathR4AMtxRC5AVec3f(AMtx *self, const AVec3 *axis,
                                                     float angle);

AMtx *CreateXRot__4AMtxf(AMtx *self, float angle)
{
    MtxFromAxisAngle__5AMathR4AMtxRC5AVec3f(self, &D_FE_229650, angle);

    return self;
}
