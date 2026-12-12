#ifndef GAMEWARE_WRLDPIPE_H
#define GAMEWARE_WRLDPIPE_H

int _rxWorldDevicePluginAttach(void);
int _rpCreatePlatformMaterialPipelines(void);
void _rpDestroyPlatformMaterialPipelines(void);
int _rpCreatePlatformWorldSectorPipelines(void);
void _rpDestroyPlatformWorldSectorPipelines(void);
int _rpCreatePlatformAtomicPipelines(void);
void _rpDestroyPlatformAtomicPipelines(void);

#endif
