/* func_L01_00E8B0 -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the stages of the camera driver for one frame.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct CameraVectors {
    VEC3 previous;                  /* 0x00 */
    VEC3 unk_0C;                    /* 0x0C */
    VEC3 current;                   /* 0x18 */
} CameraVectors;

extern CameraVectors D_L01_002D5D0C;

extern void func_L01_00CBA8(void);
extern void func_L01_00CE18(void);
extern void func_L01_00D570(void);
extern void func_L01_00DA60(void);
extern void func_L01_00F310(void);
extern void func_L01_00F550(void);
extern void func_L01_00F658(void);

void func_L01_00E8B0(void)
{
    func_L01_00CBA8();
    func_L01_00CE18();
    func_L01_00D570();
    D_L01_002D5D0C.previous = D_L01_002D5D0C.current;
    func_L01_00DA60();
    func_L01_00F550();
    func_L01_00F310();
    func_L01_00F658();
}
