#include "gameware/itools.h"

static inline void fn_writeHeader(unsigned char *arg0, unsigned char arg1, unsigned short arg2)
{
    *arg0 = arg1;
    arg0++;
    *(unsigned short *)arg0 = arg2;
    if (arg0 + 2) {
    }
}

void _rwGCNTriStripGetStats(unsigned short *arg0, unsigned int arg1, unsigned int *arg2, unsigned int *arg3, int arg4)
{
    unsigned int vertex;
    unsigned int triangles;

    triangles = 0;
    *arg2 = 0;
    *arg3 = 0;
    vertex = 0;
    while (vertex < arg1 - 2) {
        if (!(arg0[vertex] == arg0[vertex + 1] || arg0[vertex] == arg0[vertex + 2] ||
              arg0[vertex + 1] == arg0[vertex + 2])) {
            if (triangles == 0 && vertex % 2 != 0 && arg4 != 0) {
                triangles = 2;
            } else {
                triangles += 1;
            }
        } else if (triangles != 0) {
            if (arg4 != 0 && vertex < arg1 - 3) {
                if (!(arg0[vertex + 1] == arg0[vertex + 2] || arg0[vertex + 1] == arg0[vertex + 3] ||
                      arg0[vertex + 2] == arg0[vertex + 3])) {
                    if ((vertex + 1) % 2 == 0) {
                        *arg3 += triangles + 2;
                        *arg2 += 1;
                        triangles = 0;
                    } else {
                        triangles += 1;
                    }
                } else {
                    *arg3 += triangles + 2;
                    *arg2 += 1;
                    triangles = 0;
                }
            } else {
                *arg3 += triangles + 2;
                *arg2 += 1;
                triangles = 0;
            }
        }
        vertex++;
    }
    if (triangles != 0) {
        *arg3 += triangles + 2;
        *arg2 += 1;
    }
}

void _rwGCNInstanceIndicesCopy(unsigned short *arg0, unsigned int arg1, unsigned int arg2, unsigned int arg3,
                               unsigned char *arg4)
{
    unsigned int narrow;
    unsigned int wide;

    if (arg3 == 2) {
        narrow = 0;
        while (narrow < arg1) {
            *arg4 = (unsigned char)*arg0;
            arg0 = arg0 + 1;
            arg4 = arg4 + arg2;
            narrow++;
        }
    } else if (arg3 == 3) {
        wide = 0;
        while (wide < arg1) {
            *(unsigned short *)arg4 = *arg0;
            arg0 = arg0 + 1;
            arg4 = arg4 + arg2;
            wide++;
        }
    }
}

void _rwGCNInstanceIndices(unsigned short *arg0, unsigned short *arg1, unsigned int arg2, int arg3, unsigned int arg4,
                           unsigned int arg5, int arg6, unsigned char *arg7)
{
    unsigned int triangles;
    unsigned int vertex;
    unsigned int strips;
    unsigned int indices;

    strips = 0;
    indices = 0;
    triangles = 0;
    if (arg3 != 0) {
        vertex = 0;
        while (vertex < arg2 - 2) {
            if (!(arg0[vertex] == arg0[vertex + 1] || arg0[vertex] == arg0[vertex + 2] ||
                  arg0[vertex + 1] == arg0[vertex + 2])) {
                if (triangles == 0 && vertex % 2 != 0 && arg6 != 0) {
                    triangles = 2;
                } else {
                    triangles += 1;
                }
            } else if (triangles != 0) {
                if (arg6 != 0 && vertex < arg2 - 3) {
                    if (!(arg0[vertex + 1] == arg0[vertex + 2] || arg0[vertex + 1] == arg0[vertex + 3] ||
                          arg0[vertex + 2] == arg0[vertex + 3])) {
                        if ((vertex + 1) % 2 == 0) {
                            _rwGCNInstanceIndicesCopy(&arg1[vertex - triangles], triangles + 2, arg4, arg5,
                                                      arg7 + strips * 3 + indices * arg4);
                            indices += triangles + 2;
                            strips += 1;
                            triangles = 0;
                        } else {
                            triangles += 1;
                        }
                    } else {
                        _rwGCNInstanceIndicesCopy(&arg1[vertex - triangles], triangles + 2, arg4, arg5,
                                                  arg7 + strips * 3 + indices * arg4);
                        indices += triangles + 2;
                        strips += 1;
                        triangles = 0;
                    }
                } else {
                    _rwGCNInstanceIndicesCopy(&arg1[vertex - triangles], triangles + 2, arg4, arg5,
                                              arg7 + strips * 3 + indices * arg4);
                    indices += triangles + 2;
                    strips += 1;
                    triangles = 0;
                }
            }
            vertex++;
        }
        if (triangles != 0) {
            _rwGCNInstanceIndicesCopy(&arg1[vertex - triangles], triangles + 2, arg4, arg5,
                                      arg7 + strips * 3 + indices * arg4);
        }
    } else {
        _rwGCNInstanceIndicesCopy(arg1, arg2, arg4, arg5, arg7);
    }
}

static void WriteHeaders(unsigned short *arg0, unsigned int arg1, int arg2, unsigned int arg3, unsigned char arg4,
                         int arg5, unsigned char *arg6)
{
    unsigned int triangles;
    unsigned int vertex;
    unsigned int strips;
    unsigned int indices;

    strips = 0;
    indices = 0;
    triangles = 0;
    if (arg2 != 0) {
        vertex = 0;
        while (vertex < arg1 - 2) {
            if (!(arg0[vertex] == arg0[vertex + 1] || arg0[vertex] == arg0[vertex + 2] ||
                  arg0[vertex + 1] == arg0[vertex + 2])) {
                if (triangles == 0 && vertex % 2 != 0 && arg5 != 0) {
                    triangles = 2;
                } else {
                    triangles += 1;
                }
            } else if (triangles != 0) {
                if (arg5 != 0 && vertex < arg1 - 3) {
                    if (!(arg0[vertex + 1] == arg0[vertex + 2] || arg0[vertex + 1] == arg0[vertex + 3] ||
                          arg0[vertex + 2] == arg0[vertex + 3])) {
                        if ((vertex + 1) % 2 == 0) {
                            fn_writeHeader(arg6 + strips * 3 + indices * arg3, arg4, triangles + 2);
                            indices += triangles + 2;
                            strips += 1;
                            triangles = 0;
                        } else {
                            triangles += 1;
                        }
                    } else {
                        fn_writeHeader(arg6 + strips * 3 + indices * arg3, arg4, triangles + 2);
                        indices += triangles + 2;
                        strips += 1;
                        triangles = 0;
                    }
                } else {
                    fn_writeHeader(arg6 + strips * 3 + indices * arg3, arg4, triangles + 2);
                    indices += triangles + 2;
                    strips += 1;
                    triangles = 0;
                }
            }
            vertex++;
        }
        if (triangles != 0) {
            fn_writeHeader(arg6 + strips * 3 + indices * arg3, arg4, triangles + 2);
            indices += triangles + 2;
            strips += 1;
        }
    } else {
        fn_writeHeader(arg6, arg4, arg1);
    }
}

void _rwGCNDisplayListFill(RWvtxdescUnk00 *arg0, RWibufferUnk00 *arg1, RWitoolsUnk00 *arg2, unsigned int arg3, int arg4,
                           unsigned int arg5, int arg6, unsigned char arg7, RWgeominstUnk00 *arg8)
{
    float texScale;
    unsigned int texFormat;
    unsigned int normalIndices;
    unsigned int components;
    unsigned int posFormat;
    float posScale;
    unsigned int input;
    unsigned char *dst;
    unsigned int element;
    unsigned int offset;
    unsigned int triple;
    unsigned int nrmFormat;
    unsigned int clrFormat;

    offset = 0;
    WriteHeaders(arg2->unk00[9], arg3, arg4, arg5, arg7, arg6, arg1->unk00);
    offset += 3;
    for (element = 0; element < 21; element++) {
        dst = &arg1->unk00[offset];
        switch (element) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            if (((1U << element) & arg0->unk10) != 0) {
                _rwGCNInstanceIndices(arg2->unk00[9], arg2->unk00[element], arg3, arg4, arg5, 2, arg6, dst);
                offset += 1;
            }
            break;
        case 9:
            input = (arg0->unk10 & 0x600) >> 9;
            if (input == 1) {
                components = arg0->unk04 & 1;
                if (components == 1) {
                    posFormat = (arg0->unk04 >> 1) & 7;
                    posScale = 1 << ((arg0->unk04 >> 4) & 0x1F);
                    _rwGCNVtxFmtInstPos3D(dst, arg2->unk00[element], posFormat, posScale, arg3, arg5, arg8);
                    offset += rwGCNPosGetSize(arg0);
                } else if (components == 0) {
                }
            } else if (input != 0) {
                _rwGCNInstanceIndices(arg2->unk00[9], arg2->unk00[element], arg3, arg4, arg5, input, arg6, dst);
                if (input == 2) {
                    offset += 1;
                } else if (input == 3) {
                    offset += 2;
                }
            }
            break;
        case 10:
            input = (arg0->unk10 & 0x1800) >> 11;
            triple = (arg0->unk04 >> 9) & 1;
            if (triple == 1) {
                if (input == 1) {
                    offset += 3 * rwGCNNrmGetSize(arg0);
                } else if (input != 0) {
                    normalIndices = arg0->unk04 >> 31;
                    if (normalIndices == 0) {
                        normalIndices = 1;
                        _rwGCNInstanceIndices(arg2->unk00[9], arg2->unk00[element], arg3, arg4, arg5, input, arg6, dst);
                    } else {
                        normalIndices = 3;
                    }
                    if (input == 2) {
                        offset += normalIndices;
                    } else if (input == 3) {
                        offset += normalIndices * 2;
                    }
                }
            } else {
                if (input == 1) {
                    nrmFormat = (arg0->unk04 >> 10) & 7;
                    _rwGCNVtxFmtInstNrm(dst, arg2->unk00[element], nrmFormat, arg3, arg5);
                    offset += rwGCNNrmGetSize(arg0);
                } else if (input != 0) {
                    _rwGCNInstanceIndices(arg2->unk00[9], arg2->unk00[element], arg3, arg4, arg5, input, arg6, dst);
                    if (input == 2) {
                        offset += 1;
                    } else if (input == 3) {
                        offset += 2;
                    }
                }
            }
            break;
        case 11:
        case 12:
            input = (arg0->unk10 >> (13 + 2 * (element - 11))) & 3;
            if (input == 1) {
                clrFormat = (arg0->unk04 >> (14 + 4 * (element - 11))) & 7;
                _rwGCNVtxFmtInstClr(dst, arg2->unk00[element], clrFormat, arg3, arg5);
                offset += rwGCNClrGetSize(arg0, (unsigned char)(element - 11));
            } else if (input != 0) {
                _rwGCNInstanceIndices(arg2->unk00[9], arg2->unk00[element], arg3, arg4, arg5, input, arg6, dst);
                if (input == 2) {
                    offset += 1;
                } else if (input == 3) {
                    offset += 2;
                }
            }
            break;
        case 13:
            input = arg0->unk14 & 3;
            if (input == 1) {
                texScale = 1 << ((arg0->unk04 >> 25) & 0x1F);
                texFormat = (arg0->unk04 >> 22) & 7;
                _rwGCNVtxFmtInstTex(dst, arg2->unk00[element], texFormat, texScale, arg3, arg5);
                offset += rwGCNTexGetSize(arg0, 0);
            } else if (input != 0) {
                _rwGCNInstanceIndices(arg2->unk00[9], arg2->unk00[element], arg3, arg4, arg5, input, arg6, dst);
                if (input == 2) {
                    offset += 1;
                } else if (input == 3) {
                    offset += 2;
                }
            }
            break;
        case 14:
            input = (arg0->unk14 & 0xC) >> 2;
            if (input == 1) {
                texFormat = (arg0->unk08 >> 1) & 7;
                texScale = (1 << (arg0->unk08 >> 4)) & 0x1F;
                _rwGCNVtxFmtInstTex(dst, arg2->unk00[element], texFormat, texScale, arg3, arg5);
                offset += rwGCNTexGetSize(arg0, 1);
            } else if (input != 0) {
                _rwGCNInstanceIndices(arg2->unk00[9], arg2->unk00[element], arg3, arg4, arg5, input, arg6, dst);
                if (input == 2) {
                    offset += 1;
                } else if (input == 3) {
                    offset += 2;
                }
            }
            break;
        case 15:
            input = (arg0->unk14 & 0x30) >> 4;
            if (input == 1) {
                texFormat = (arg0->unk08 >> 10) & 7;
                texScale = (1 << (arg0->unk08 >> 13)) & 0x1F;
                _rwGCNVtxFmtInstTex(dst, arg2->unk00[element], texFormat, texScale, arg3, arg5);
                offset += rwGCNTexGetSize(arg0, 2);
            } else if (input != 0) {
                _rwGCNInstanceIndices(arg2->unk00[9], arg2->unk00[element], arg3, arg4, arg5, input, arg6, dst);
                if (input == 2) {
                    offset += 1;
                } else if (input == 3) {
                    offset += 2;
                }
            }
            break;
        case 16:
            input = (arg0->unk14 & 0xC0) >> 6;
            if (input == 1) {
                texFormat = (arg0->unk08 >> 19) & 7;
                texScale = (1 << (arg0->unk08 >> 22)) & 0x1F;
                _rwGCNVtxFmtInstTex(dst, arg2->unk00[element], texFormat, texScale, arg3, arg5);
                offset += rwGCNTexGetSize(arg0, 3);
            } else if (input != 0) {
                _rwGCNInstanceIndices(arg2->unk00[9], arg2->unk00[element], arg3, arg4, arg5, input, arg6, dst);
                if (input == 2) {
                    offset += 1;
                } else if (input == 3) {
                    offset += 2;
                }
            }
            break;
        case 17:
            input = (arg0->unk14 & 0x300) >> 8;
            if (input == 1) {
                texFormat = (arg0->unk08 >> 28) & 7;
                texScale = (1 << arg0->unk0C) & 0x1F;
                _rwGCNVtxFmtInstTex(dst, arg2->unk00[element], texFormat, texScale, arg3, arg5);
                offset += rwGCNTexGetSize(arg0, 4);
            } else if (input != 0) {
                _rwGCNInstanceIndices(arg2->unk00[9], arg2->unk00[element], arg3, arg4, arg5, input, arg6, dst);
                if (input == 2) {
                    offset += 1;
                } else if (input == 3) {
                    offset += 2;
                }
            }
            break;
        case 18:
            input = (arg0->unk14 & 0xC00) >> 10;
            if (input == 1) {
                texFormat = (arg0->unk0C >> 6) & 7;
                texScale = (1 << (arg0->unk0C >> 9)) & 0x1F;
                _rwGCNVtxFmtInstTex(dst, arg2->unk00[element], texFormat, texScale, arg3, arg5);
                offset += rwGCNTexGetSize(arg0, 5);
            } else if (input != 0) {
                _rwGCNInstanceIndices(arg2->unk00[9], arg2->unk00[element], arg3, arg4, arg5, input, arg6, dst);
                if (input == 2) {
                    offset += 1;
                } else if (input == 3) {
                    offset += 2;
                }
            }
            break;
        case 19:
            input = (arg0->unk14 & 0x3000) >> 12;
            if (input == 1) {
                texFormat = (arg0->unk0C >> 15) & 7;
                texScale = (1 << (arg0->unk0C >> 18)) & 0x1F;
                _rwGCNVtxFmtInstTex(dst, arg2->unk00[element], texFormat, texScale, arg3, arg5);
                offset += rwGCNTexGetSize(arg0, 6);
            } else if (input != 0) {
                _rwGCNInstanceIndices(arg2->unk00[9], arg2->unk00[element], arg3, arg4, arg5, input, arg6, dst);
                if (input == 2) {
                    offset += 1;
                } else if (input == 3) {
                    offset += 2;
                }
            }
            break;
        case 20:
            input = (arg0->unk14 & 0xC000) >> 14;
            if (input == 1) {
                texFormat = (arg0->unk0C >> 24) & 7;
                texScale = (1 << (arg0->unk0C >> 27)) & 0x1F;
                _rwGCNVtxFmtInstTex(dst, arg2->unk00[element], texFormat, texScale, arg3, arg5);
                offset += rwGCNTexGetSize(arg0, 7);
            } else if (input != 0) {
                _rwGCNInstanceIndices(arg2->unk00[9], arg2->unk00[element], arg3, arg4, arg5, input, arg6, dst);
                if (input == 2) {
                    offset += 1;
                } else if (input == 3) {
                    offset += 2;
                }
            }
            break;
        }
    }
}
