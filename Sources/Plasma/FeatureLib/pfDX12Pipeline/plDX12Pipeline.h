
#include "plPipeline/pl3DPipeline.h"
#include "plDX12Enumerate.h"

#include "plSurface/plLayerInterface.h"
#include "hsMatrix44.h"
#include "plPipeline/plFogEnvironment.h"
#include "plPipeline/hsG3DDeviceSelector.h"
#include "hsGeometry3.h"
#include "hsColorRGBA.h"
#include "hsGDeviceRef.h"
#include "hsPoint2.h"
#include <plPipeline/plNullPipeline.h>

class plDX12Pipeline : public pl3DPipeline<plNullPipelineDevice>
{
public:
    plDX12Pipeline(hsDisplayHndl display, hsWindowHndl window, const hsG3DDeviceModeRecord* devModeRec);
    static plDX12Enumerate dx12Enum;

    CLASSNAME_REGISTER(plDX12Pipeline);
    GETINTERFACE_ANY(plDX12Pipeline, plPipeline);

    bool          PreRender(plDrawable* drawable, std::vector<int16_t>& visList, plVisMgr* visMgr = nullptr) override { return false; }
    bool          PrepForRender(plDrawable* drawable, std::vector<int16_t>& visList, plVisMgr* visMgr = nullptr) override { return false; }
    plTextFont*   MakeTextFont(ST::string face, uint16_t size) override { return nullptr; }
    void          CheckVertexBufferRef(plGBufferGroup* owner, uint32_t idx) override {}
    void          CheckIndexBufferRef(plGBufferGroup* owner, uint32_t idx) override {}
    bool          OpenAccess(plAccessSpan& dst, plDrawableSpans* d, const plVertexSpan* span, bool readOnly) override { return false; }
    bool          CloseAccess(plAccessSpan& acc) override { return false; }
    void          CheckTextureRef(plLayerInterface* lay) override {}
    void          PushRenderRequest(plRenderRequest* req) override {}
    void          PopRenderRequest(plRenderRequest* req) override {}
    void          ClearRenderTarget(plDrawable* d) override {}
    void          ClearRenderTarget(const hsColorRGBA* col = nullptr, const float* depth = nullptr) override {}
    hsGDeviceRef* MakeRenderTargetRef(plRenderTarget* owner) override { return nullptr; }
    bool          BeginRender() override { return false; }
    bool          EndRender() override { return false; }
    void          RenderScreenElements() override {}
    bool          IsFullScreen() const override { return false; }
    void          Resize(uint32_t width, uint32_t height) override {}
    void          LoadResources() override {}
    bool          SetGamma(float eR, float eG, float eB) override { return false; }
    bool          SetGamma(const uint16_t* const tabR, const uint16_t* const tabG, const uint16_t* const tabB) override { return false; }
    bool          CaptureScreen(plMipmap* dest, bool flipVertical = false, uint16_t desiredWidth = 0, uint16_t desiredHeight = 0) override { return false; }
    plMipmap*     ExtractMipMap(plRenderTarget* targ) override { return nullptr; }
    void          GetSupportedDisplayModes(std::vector<plDisplayMode>* res, int ColorDepth = 32) override {}
    int           GetMaxAnisotropicSamples() override { return 0; }
    int           GetMaxAntiAlias(int Width, int Height, int ColorDepth) override { return 0; }
    void          ResetDisplayDevice(int Width, int Height, int ColorDepth, bool Windowed, int NumAASamples, int MaxAnisotropicSamples, bool vSync = false) override {}
    void          RenderSpans(plDrawableSpans* ice, const std::vector<int16_t>& visList) override {}
};