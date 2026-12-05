#ifdef BN_PLATFORM_APPLE

#include "pch.h"
#include "Bottleneck/Utils/PlatformUtils.h"

#include "FileDialog.h"

namespace Bottleneck {
    std::string FileDialogs::OpenFile(const char* filter) {
        return openMacFileDialog().string();
    }

    std::string FileDialogs::SaveFile(const char* filter) {
        return saveMacFileDialog().string();
    }

}

#endif
