/* func_FE_089070 -- 524 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Expands the two 16-bit colours of a DXT block to 32 bits and works out the other two:
 * two steps between them, or their average and a transparent black.
 *
 * From the DDS Library (libs/ddslib/ddslib.c of GtkRadiant), which is based on code from
 * Nvidia's DDS example:
 * Copyright (c) 2003 Randy Reddig
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without modification,
 * are permitted provided that the following conditions are met:
 *
 * Redistributions of source code must retain the above copyright notice, this list
 * of conditions and the following disclaimer.
 *
 * Redistributions in binary form must reproduce the above copyright notice, this
 * list of conditions and the following disclaimer in the documentation and/or
 * other materials provided with the distribution.
 *
 * Neither the names of the copyright holders nor the names of its contributors may
 * be used to endorse or promote products derived from this software without
 * specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND
 * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
 * WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
 * DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR CONTRIBUTORS BE LIABLE FOR
 * ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
 * (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
 * LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON
 * ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
 * SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

typedef struct {
    unsigned char r, g, b, a;
} ddsColor_t;

typedef struct {
    unsigned short colors[2];
    unsigned char row[4];
} ddsColorBlock_t;

extern short DDSLittleShort__Fs(short x);

void func_FE_089070(ddsColorBlock_t *block, ddsColor_t colors[4])
{
    unsigned short word;

    word = DDSLittleShort__Fs(block->colors[0]);
    colors[0].a = 0xFF;
    colors[0].b = word;
    colors[0].b <<= 3;
    colors[0].b |= colors[0].b >> 5;
    word >>= 5;
    colors[0].g = word;
    colors[0].g <<= 2;
    colors[0].g |= colors[0].g >> 5;
    word >>= 6;
    colors[0].r = word;
    colors[0].r <<= 3;
    colors[0].r |= colors[0].r >> 5;

    word = DDSLittleShort__Fs(block->colors[1]);
    colors[1].a = 0xFF;
    colors[1].b = word;
    colors[1].b <<= 3;
    colors[1].b |= colors[1].b >> 5;
    word >>= 5;
    colors[1].g = word;
    colors[1].g <<= 2;
    colors[1].g |= colors[1].g >> 5;
    word >>= 6;
    colors[1].r = word;
    colors[1].r <<= 3;
    colors[1].r |= colors[1].r >> 5;

    if (block->colors[0] > block->colors[1]) {
        word = ((unsigned short)colors[0].r * 2 + (unsigned short)colors[1].r) / 3;
        colors[2].r = word;
        word = ((unsigned short)colors[0].g * 2 + (unsigned short)colors[1].g) / 3;
        colors[2].g = word;
        word = ((unsigned short)colors[0].b * 2 + (unsigned short)colors[1].b) / 3;
        colors[2].b = word;
        colors[2].a = 0xFF;
        word = ((unsigned short)colors[0].r + (unsigned short)colors[1].r * 2) / 3;
        colors[3].r = word;
        word = ((unsigned short)colors[0].g + (unsigned short)colors[1].g * 2) / 3;
        colors[3].g = word;
        word = ((unsigned short)colors[0].b + (unsigned short)colors[1].b * 2) / 3;
        colors[3].b = word;
        colors[3].a = 0xFF;
    } else {
        word = ((unsigned short)colors[0].r + (unsigned short)colors[1].r) / 2;
        colors[2].r = word;
        word = ((unsigned short)colors[0].g + (unsigned short)colors[1].g) / 2;
        colors[2].g = word;
        word = ((unsigned short)colors[0].b + (unsigned short)colors[1].b) / 2;
        colors[2].b = word;
        colors[2].a = 0xFF;
        colors[3].r = 0;
        colors[3].g = 0;
        colors[3].b = 0;
        colors[3].a = 0;
    }
}
