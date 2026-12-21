set(pfDX12Pipeline_SOURCES
    plDX12Enumerate.cpp
    plDX12Pipeline.cpp
)

set(pfDX12Pipeline_HEADERS
    plDX12Enumerate.h
    plDX12Pipeline.h
)

plasma_library(pfDX12Pipeline
    FOLDER FeatureLib
    SOURCES ${pfDX12Pipeline_SOURCES} ${pfDX12Pipeline_HEADERS}
)
target_link_libraries(pfDX12Pipeline
    PUBLIC
        CoreLib
        pnNucleusInc
        plDrawable
        plPipeline
        plSurface
    PRIVATE
        pnMessage
        pnNetCommon
        pnSceneObject
        plAvatar
        plGImage
        plGLight
        plMessage
        plMessageBox
        plResMgr
        plScene
        plStatusLog
        pfCamera # plDXPipeline
        ${D3D12_LIBRARIES}
    INTERFACE
        pnFactory
)

source_group("Source Files" FILES ${pfDX12Pipeline_SOURCES})
source_group("Header Files" FILES ${pfDX12Pipeline_HEADERS})
