#include "plDX12Pipeline.h"

plDX12Enumerate plDX12Pipeline::dx12Enum;

plDX12Pipeline::plDX12Pipeline(hsDisplayHndl display, hsWindowHndl window, const hsG3DDeviceModeRecord* devModeRec)
    : pl3DPipeline(devModeRec)
{
}