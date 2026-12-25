/* HUD_IsWidgetBlockValid__Fv -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the status of the loaded widget block says that it is ready and
 * that its version and signature are right.
 */

typedef struct Bool8 {
    unsigned char value;
} Bool8;

typedef struct WidgetStatus {
    unsigned char ready;            /* 0x00 */
    unsigned char versionOk;        /* 0x01 */
    unsigned char signatureOk;      /* 0x02 */
    unsigned char missing;          /* 0x03 */
} WidgetStatus;

extern WidgetStatus D_FE_001A17C0;

/* A C++ member function returning a one-byte bool. */
static __inline__ Bool8 IsValid(const WidgetStatus *self)
{
    Bool8 result;

    result.value = self->ready && ((self->signatureOk != 0) & (self->versionOk != 0));
    return result;
}

int HUD_IsWidgetBlockValid__Fv(void)
{
    return IsValid(&D_FE_001A17C0).value;
}
