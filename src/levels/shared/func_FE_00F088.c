/* func_FE_00F088 -- 352 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the viewport of a camera: keeps its centre, half size and depth offset, and
 * scales the projection matrix to the units of the rasteriser.
 */

typedef struct ViewCamera {
    float screen[4][4];                     /* 0x00 */
    char pad_40[0x40];
    float projection[4][4];                 /* 0x80 */
    float centerX;                          /* 0xC0 */
    float centerY;                          /* 0xC4 */
    float centerZ;                          /* 0xC8 */
    float halfWidth;                        /* 0xCC */
    float halfHeight;                       /* 0xD0 */
    float clipX;                            /* 0xD4 */
    float clipY;                            /* 0xD8 */
} ViewCamera;

void func_FE_00F088(ViewCamera *self, int x, int y, int width, int height, int originX, int originY,
    float depth, float scaleX, float scaleY)
{
    float halfWidth = width >> 1;
    float halfHeight = height >> 1;

    self->centerX = x - originX;
    self->centerY = y - originY;
    self->centerZ = depth + 32767.5f;
    self->halfWidth = halfWidth;
    self->halfHeight = halfHeight;
    self->clipX = halfWidth * scaleX;
    self->clipY = halfHeight * scaleY;

    self->screen[0][0] = halfWidth * self->projection[0][0];
    self->screen[1][0] = halfWidth * self->projection[1][0];
    self->screen[2][0] = halfWidth * self->projection[2][0];
    self->screen[3][0] = halfWidth * self->projection[3][0];
    self->screen[0][1] = -halfHeight * self->projection[0][1];
    self->screen[1][1] = -halfHeight * self->projection[1][1];
    self->screen[2][1] = -halfHeight * self->projection[2][1];
    self->screen[3][1] = -halfHeight * self->projection[3][1];
    self->screen[0][2] = self->projection[0][2] * -32767.5f;
    self->screen[1][2] = self->projection[1][2] * -32767.5f;
    self->screen[2][2] = self->projection[2][2] * -32767.5f;
    self->screen[3][2] = self->projection[3][2] * -32767.5f;
    self->screen[0][3] = self->projection[0][3];
    self->screen[1][3] = self->projection[1][3];
    self->screen[2][3] = self->projection[2][3];
    self->screen[3][3] = self->projection[3][3];
}
