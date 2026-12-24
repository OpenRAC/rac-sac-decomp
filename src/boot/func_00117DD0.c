/* func_00117DD0 -- 260 bytes.
 *
 * A function of the boot executable at 0x00117DD0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Reads the common information record that belongs to a frame entry: its
 * augmentation string, exception table pointer, code and data alignment and
 * return column. Returns the address of the first unwind instruction, or null
 * for an unknown augmentation.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01E98E48.c.
 */

/* Adapted by rac5-sm-decomp from OpenRAC/rac2-decomp src/core/00123C28-rc2.c,
 * whose notice follows. */

/* SPDX-License-Identifier: MIT
 * MIT License
 *
 * Copyright (c) 2026 RC2 decomp contributions
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */

typedef int s32;

extern int func_00184C34(const char *, const char *);
extern unsigned int func_00184E98(const char *);
extern unsigned char *func_001176D8(s32, s32);
extern unsigned char *func_00117720(s32, s32);
extern const char D_001FBAF0[];
extern const char D_001FBAF8[];

struct BootCieInfo {
    const char *augmentation;
    void *exception_table;
    int code_alignment;
    int data_alignment;
    unsigned int return_column;
};

typedef struct {
    s32 value;
} __attribute__((packed)) Unaligned32;

const unsigned char *func_00117DD0(const unsigned char *entry,
                                   struct BootCieInfo *info)
{
    unsigned int length;
    const unsigned char *cie;
    const unsigned char *augmentation_end;
    const unsigned char *read_ptr;

    cie = entry - *(const s32 *)(entry + 4) + 0xD;
    info->augmentation = (const char *)cie;
    if (func_00184C34(info->augmentation, D_001FBAF0) != 0 &&
        func_00184C34(info->augmentation, D_001FBAF8) != 0 &&
        *info->augmentation != 'z')
        return 0;

    augmentation_end = (const unsigned char *)info->augmentation +
                       func_00184E98(info->augmentation);
    read_ptr = augmentation_end + 1;
    if (func_00184C34(info->augmentation, D_001FBAF8) == 0) {
        info->exception_table = (void *)((Unaligned32 *)read_ptr)->value;
        read_ptr = augmentation_end + 5;
    } else {
        info->exception_table = 0;
    }

    read_ptr = func_00117720((s32)func_001176D8((s32)read_ptr,
                                          (s32)&info->code_alignment),
                           (s32)&info->data_alignment);
    info->return_column = *read_ptr++;
    if (*info->augmentation == 'z') {
        read_ptr = func_001176D8((s32)read_ptr, (s32)&length);
        read_ptr += length;
    }
    return read_ptr;
}
