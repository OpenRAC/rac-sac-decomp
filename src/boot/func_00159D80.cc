/* func_00159D80 -- 876 bytes.
 *
 * Sets the position, the velocity and the two directions of one of the four
 * listeners of the sound system. Each argument may be left out. The old value is
 * kept beside the new one, except for the position, whose new value is stored in
 * both places; a change is marked, and the direction to the right is computed from
 * the other two; a flag of the system turns the z axis round.
 * Returns 37 for a listener that does not exist, otherwise 0.
 */

struct Vector {
    float x, y, z;
};

struct Listener {
    Vector mPosition;           /* 0x00 */
    Vector mLastPosition;       /* 0x0C */
    Vector mVelocity;           /* 0x18 */
    Vector mLastVelocity;       /* 0x24 */
    Vector mUp;                 /* 0x30 */
    Vector mLastUp;             /* 0x3C */
    Vector mForward;            /* 0x48 */
    Vector mLastForward;        /* 0x54 */
    Vector mRight;              /* 0x60 */
    int mMoved;                 /* 0x6C */
    int mTurned;                /* 0x70 */
};

/* Cross product of two vectors. */
static inline void Cross(Vector *result, const Vector *a, const Vector *b)
{
    result->x = a->y * b->z - a->z * b->y;
    float y = a->z * b->x - a->x * b->z;
    float z = a->x * b->y - a->y * b->x;
    result->y = y;
    result->z = z;
}

class SystemI {
public:
    int func_00159D80(unsigned int listener, const Vector *position, const Vector *velocity, const Vector *forward,
                      const Vector *up);
    char pad_000[0x1C];
    unsigned int mFlags;        /* 0x01C */
    char pad_020[0x508];
    Listener mListener[4];      /* 0x528 */
};

int SystemI::func_00159D80(unsigned int listener, const Vector *position, const Vector *velocity, const Vector *forward,
                            const Vector *up)
{
    if (listener >= 4) return 37;
    if (forward) {
        if (mListener[listener].mLastForward.x != forward->x ||
            mListener[listener].mLastForward.y != forward->y ||
            mListener[listener].mLastForward.z != forward->z) {
            mListener[listener].mTurned = 1;
        }
        mListener[listener].mLastForward = mListener[listener].mForward;
        mListener[listener].mForward = *forward;
    }
    if (up) {
        if (mListener[listener].mLastUp.x != up->x ||
            mListener[listener].mLastUp.y != up->y ||
            mListener[listener].mLastUp.z != up->z) {
            mListener[listener].mTurned = 1;
        }
        mListener[listener].mLastUp = mListener[listener].mUp;
        mListener[listener].mUp = *up;
    }
    if (position) {
        if (mListener[listener].mLastPosition.x != position->x ||
            mListener[listener].mLastPosition.y != position->y ||
            mListener[listener].mLastPosition.z != position->z) {
            mListener[listener].mMoved = 1;
        }
        mListener[listener].mPosition = *position;
        mListener[listener].mLastPosition = mListener[listener].mPosition;
    }
    if (velocity) {
        if (mListener[listener].mLastVelocity.x != velocity->x ||
            mListener[listener].mLastVelocity.y != velocity->y ||
            mListener[listener].mLastVelocity.z != velocity->z) {
            mListener[listener].mMoved = 1;
        }
        mListener[listener].mLastVelocity = mListener[listener].mVelocity;
        mListener[listener].mVelocity = *velocity;
    }

    Vector front, top;

    top = mListener[listener].mUp;
    front = mListener[listener].mForward;
    if (mFlags & 2) {
        top.z = -top.z;
        front.z = -front.z;
    }
    Cross(&mListener[listener].mRight, &top, &front);
    return 0;
}
