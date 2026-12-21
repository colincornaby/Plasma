/*==LICENSE==*

CyanWorlds.com Engine - MMOG client, server and tools
Copyright (C) 2011  Cyan Worlds, Inc.

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program.  If not, see <http://www.gnu.org/licenses/>.

Additional permissions under GNU GPL version 3 section 7

If you modify this Program, or any covered work, by linking or
combining it with any of RAD Game Tools Bink SDK, Autodesk 3ds Max SDK,
NVIDIA PhysX SDK, Microsoft DirectX SDK, OpenSSL library, Independent
JPEG Group JPEG library, Microsoft Windows Media SDK, or Apple QuickTime SDK
(or a modified version of those libraries),
containing parts covered by the terms of the Bink SDK EULA, 3ds Max EULA,
PhysX SDK EULA, DirectX SDK EULA, OpenSSL and SSLeay licenses, IJG
JPEG Library README, Windows Media SDK EULA, or QuickTime SDK EULA, the
licensors of this Program grant you additional
permission to convey the resulting work. Corresponding Source for a
non-source form of such a combination shall include the source code for
the parts of OpenSSL and IJG JPEG Library used as well as that of the covered
work.

You can contact Cyan Worlds, Inc. by email legal@cyan.com
 or by snail mail at:
      Cyan Worlds, Inc.
      14617 N Newport Hwy
      Mead, WA   99021

*==LICENSE==*/

#include "d3d12.h"
#include <string_theory/format>
#include "plDX12Enumerate.h"
#include "plPipeline/hsG3DDeviceSelector.h"
#include <dxgi1_3.h>
#include <wrl/client.h>
static IDXGIFactory2* fDXGIFactory;
static ID3D12Device5* mDevice;

using Microsoft::WRL::ComPtr;

void plDX12Enumerate::Enumerate(std::vector<hsG3DDeviceRecord>& records, hsDisplayHndl display)
{
    CreateDXGIFactory2(0, IID_PPV_ARGS(&fDXGIFactory));

    std::vector<ComPtr<IDXGIAdapter>> adapters;
    ComPtr<IDXGIAdapter>              foundAdapter;

    HRESULT hardwareResult = E_FAIL;
    for (UINT adapterIndex = 0; fDXGIFactory->EnumAdapters(adapterIndex, &foundAdapter) == S_OK; ++adapterIndex)
    {
        ComPtr<ID3D12Device> device = nullptr;
        hardwareResult = D3D12CreateDevice(foundAdapter.Get(), D3D_FEATURE_LEVEL_12_2, IID_PPV_ARGS(&device));

        if (SUCCEEDED(hardwareResult)) {
            hardwareResult = device->QueryInterface(IID_PPV_ARGS(&mDevice));
            break;
        }
    }

    DXGI_ADAPTER_DESC description;
    foundAdapter->GetDesc(&description);

    hsG3DDeviceRecord &record = records.emplace_back();
    record.SetDeviceDesc(ST::string(description.Description));
    record.GetModes().emplace_back(hsG3DDeviceMode(800, 600, 32));
    record.SetMemoryBytes(description.DedicatedVideoMemory);
    record.SetG3DDeviceType(hsG3DDeviceSelector::kDevTypeDirect3D12);
}