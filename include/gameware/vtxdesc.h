#ifndef GAMEWARE_VTXDESC_H
#define GAMEWARE_VTXDESC_H

typedef struct RWvtxdescUnk00 {
    int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0C;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned char unk1C;
} RWvtxdescUnk00;

void _rwVertexDescriptorInit(RWvtxdescUnk00 *arg0);
void _rwGCNVertexDescSetVAT(RWvtxdescUnk00 *arg0, int arg1);
void _rwGCNVertexDescSetElementAttr(RWvtxdescUnk00 *arg0, int arg1, int arg2, unsigned int arg3, unsigned char arg4);
void _rwGCNVertexDescSetElementDesc(RWvtxdescUnk00 *arg0, int arg1, int arg2);
void _rwGCNVertexDescSetNumIndexedAttr(RWvtxdescUnk00 *arg0, unsigned char arg1);

#endif
