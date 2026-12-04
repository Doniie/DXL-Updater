#include "updater.h"
#include "security.h"

#include <iostream>

namespace dxl {

int RunUpdate(const UpdateConfig& config) {
    if (!IsHttpsUrl(config.manifestUrl)) {
        std::cerr << "Error: manifest URL must use HTTPS.\n";
        return 2;
    }

    std::error_code ec;
    if (!std::filesystem::exists(config.targetDll, ec) || ec) {
        std::cerr << "Error: target DLL does not exist.\n";
        return 3;
    }

    // Fail closed: no network download or file replacement is performed yet.
    // Before enabling updates, implement and test:
    // 1. HTTPS fetch with certificate validation, host/redirect allowlist and size cap.
    // 2. Detached signature verification over the exact manifest bytes.
    // 3. Strict JSON/schema/version/filename validation.
    // 4. DLL SHA-256 comparison and exact Authenticode publisher certificate pin.
    // 5. Same-volume staging, durable backup/journal, atomic replacement and rollback.
    // 6. Post-update application/plugin health check before deleting the backup.
    std::cerr << "Update installation is disabled: signed-manifest verification "
                 "and rollback are not implemented in this starter.\n";
    std::cerr << "Target: " << config.targetDll.string() << "\n";
    std::cerr << "Current version: " << config.currentVersion << "\n";
    return 10;
}

} // namespace dxl
