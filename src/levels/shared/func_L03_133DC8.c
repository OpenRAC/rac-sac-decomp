/* func_L03_133DC8 -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the update that belongs to the object's current state, with the same
 * arguments, and returns its result; unknown states give 0.
 */

struct MATRIX4;
struct VEC3;
struct NavCollisionParams;
struct NavCollisionFloor;

typedef struct RailUser {
    char pad_00[0x40];
    int state;                              /* 0x40 */
} RailUser;

extern int func_L03_1339E0(RailUser *self, struct MATRIX4 *matrix, const struct VEC3 *move,
    const struct NavCollisionParams *params, struct NavCollisionFloor *floor);
extern int func_L03_1333E0(RailUser *self, struct MATRIX4 *matrix, const struct VEC3 *move,
    const struct NavCollisionParams *params, struct NavCollisionFloor *floor);
extern int func_L03_133BD8(RailUser *self, struct MATRIX4 *matrix, const struct VEC3 *move,
    const struct NavCollisionParams *params, struct NavCollisionFloor *floor);

int func_L03_133DC8(RailUser *self, struct MATRIX4 *matrix, const struct VEC3 *move,
    const struct NavCollisionParams *params, struct NavCollisionFloor *floor)
{
    switch (self->state) {
    case 0:
        return func_L03_1339E0(self, matrix, move, params, floor);
    case 1:
        return func_L03_1333E0(self, matrix, move, params, floor);
    case 2:
    case 3:
    case 4:
        return func_L03_133BD8(self, matrix, move, params, floor);
    default:
        return 0;
    }
}
