/* CURSOR_SetScale__Fff -- 20 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the horizontal and the vertical scale of the cursor.
 */

typedef struct VEC2 {
    float x;
    float y;
} VEC2;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct Cursor {
    VEC2 screenPos;                 /* 0x00 */
    VEC4 worldPos;                  /* 0x08 */
    float speed;                    /* 0x18 */
    float acceleration;             /* 0x1C */
    unsigned int icon;              /* 0x20 */
    float unk_24;                   /* 0x24 */
    float scaleX;                   /* 0x28 */
    float scaleY;                   /* 0x2C */
    unsigned int color;             /* 0x30 */
    unsigned int context;           /* 0x34 */
    unsigned char enabled;          /* 0x38 */
    unsigned char staticCamera;     /* 0x39 */
} Cursor;

extern Cursor D_L01_0031C590;

void CURSOR_SetScale__Fff(float x, float y)
{
    D_L01_0031C590.scaleX = x;
    D_L01_0031C590.scaleY = y;
}
