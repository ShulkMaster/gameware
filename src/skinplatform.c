#include "gameware/skinplatform.h"
#include "gameware/skingcn.h"

RWp2coreUnk01 *RpSkinGetGameCubePipeline(int arg0)
{
    RWp2coreUnk01 *found = *(_rpSkinGlobals.unk24 + arg0);

    return found;
}
