/* CURSOR_Init__Fv -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts the cursor in the middle of the screen, white, hidden and at rest.
 */

typedef struct VEC2 {
    float x;
    float y;
} VEC2;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct Cursor {
    VEC2 screenPos;                         /* 0x00 */
    VEC4 worldPos;                          /* 0x08 */
    float speed;                            /* 0x18 */
    float acceleration;                     /* 0x1C */
    unsigned int icon;                      /* 0x20 */
    float alpha;                            /* 0x24 */
    float scaleX;                           /* 0x28 */
    float scaleY;                           /* 0x2C */
    unsigned int color;                     /* 0x30 */
    unsigned int player;                    /* 0x34 */
    unsigned char active;                   /* 0x38 */
    unsigned char screenOnly;               /* 0x39 */
} Cursor;

extern Cursor D_L01_0031C590;

static __inline__ void FillVector(VEC4 *v, float value)
{
    v->x = value;
    v->y = value;
    v->z = value;
    v->w = value;
}

void CURSOR_Init__Fv(void)
{
    Cursor *cursor = &D_L01_0031C590;

    cursor->speed = 0.0f;
    cursor->icon = 0;
    cursor->acceleration = 0.0f;
    cursor->alpha = 0.0f;
    cursor->scaleX = 1.0f;
    cursor->scaleY = 1.0f;
    cursor->screenOnly = 1;
    cursor->color = 0xFFFFFFFF;
    cursor->active = 0;
    cursor->screenPos.x = 0.5f;
    cursor->screenPos.y = 0.5f;
    FillVector(&cursor->worldPos, cursor->speed);
}
