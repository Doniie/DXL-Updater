#include "security.h"

#include <windows.h>
#include <bcrypt.h>
#include <wintrust.h>
#include <softpub.h>

#include <array>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <vector>

#pragma comment(lib, "bcrypt.lib")
#pragma comment(lib, "wintrust.lib")

namespace dxl {

std::string Sha256FileHex(const std::filesystem::path& file) {
    BCRYPT_ALG_HANDLE algorithm = nullptr;
    BCRYPT_HASH_HANDLE hash = nullptr;
    DWORD objectLength = 0, hashLength = 0, copied = 0;
    std::vector<UCHAR> hashObject;
    std::array<UCHAR, 32> digest{};

    NTSTATUS status = BCryptOpenAlgorithmProvider(
        &algorithm, BCRYPT_SHA256_ALGORITHM, nullptr, 0);
    if (status < 0) return {};

    auto cleanup = [&]() {
        if (hash) BCryptDestroyHash(hash);
        if (algorithm) BCryptCloseAlgorithmProvider(algorithm, 0);
    };

    status = BCryptGetProperty(algorithm, BCRYPT_OBJECT_LENGTH,
        reinterpret_cast<PUCHAR>(&objectLength), sizeof(objectLength), &copied, 0);
    if (status < 0) { cleanup(); return {}; }

    status = BCryptGetProperty(algorithm, BCRYPT_HASH_LENGTH,
        reinterpret_cast<PUCHAR>(&hashLength), sizeof(hashLength), &copied, 0);
    if (status < 0 || hashLength != digest.size()) { cleanup(); return {}; }

    hashObject.resize(objectLength);
    status = BCryptCreateHash(algorithm, &hash, hashObject.data(),
        objectLength, nullptr, 0, 0);
    if (status < 0) { cleanup(); return {}; }

    std::ifstream input(file, std::ios::binary);
    if (!input) { cleanup(); return {}; }

    std::array<char, 64 * 1024> buffer{};
    while (input) {
        input.read(buffer.data(), static_cast<std::streamsize>(buffer.size()));
        const auto count = input.gcount();
        if (count > 0) {
            status = BCryptHashData(hash,
                reinterpret_cast<PUCHAR>(buffer.data()),
                static_cast<ULONG>(count), 0);
            if (status < 0) { cleanup(); return {}; }
        }
    }
    if (!input.eof()) { cleanup(); return {}; }

    status = BCryptFinishHash(hash, digest.data(),
        static_cast<ULONG>(digest.size()), 0);
    cleanup();
    if (status < 0) return {};

    std::ostringstream out;
    out << std::hex << std::setfill('0');
    for (UCHAR byte : digest)
        out << std::setw(2) << static_cast<unsigned int>(byte);
    return out.str();
}

bool VerifyAuthenticodeTrust(const std::filesystem::path& file) {
    WINTRUST_FILE_INFO fileInfo{};
    fileInfo.cbStruct = sizeof(fileInfo);
    fileInfo.pcwszFilePath = file.c_str();

    WINTRUST_DATA trustData{};
    trustData.cbStruct = sizeof(trustData);
    trustData.dwUIChoice = WTD_UI_NONE;
    trustData.fdwRevocationChecks = WTD_REVOKE_WHOLECHAIN;
    trustData.dwUnionChoice = WTD_CHOICE_FILE;
    trustData.pFile = &fileInfo;
    trustData.dwStateAction = WTD_STATEACTION_VERIFY;
    trustData.dwProvFlags = WTD_REVOCATION_CHECK_CHAIN_EXCLUDE_ROOT;

    GUID policy = WINTRUST_ACTION_GENERIC_VERIFY_V2;
    const LONG result = WinVerifyTrust(nullptr, &policy, &trustData);

    trustData.dwStateAction = WTD_STATEACTION_CLOSE;
    WinVerifyTrust(nullptr, &policy, &trustData);
    return result == ERROR_SUCCESS;
}

bool IsHttpsUrl(const std::string& url) {
    constexpr char prefix[] = "https://";
    return url.size() > sizeof(prefix) - 1 &&
        _strnicmp(url.c_str(), prefix, sizeof(prefix) - 1) == 0;
}

} // namespace dxl
