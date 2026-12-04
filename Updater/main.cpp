#include "updater.h"

#include <iostream>
#include <string>

int main(int argc, char** argv) {
    if (argc != 4) {
        std::cerr << "Usage:\n"
                  << "  DXL-Updater.exe <manifest-https-url> <target-dll-path> <current-version>\n";
        return 1;
    }

    dxl::UpdateConfig config;
    config.manifestUrl = argv[1];
    config.targetDll = argv[2];
    config.currentVersion = argv[3];
    return dxl::RunUpdate(config);
}
