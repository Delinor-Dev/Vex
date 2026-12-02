#include "../include/saver.hpp"

bool m_Save(
const    std::string& name, 
const    std::string& version,
const    std::string& inpath,
const    std::string& outpath,
const    std::vector<std::string>& ignorelist)
{
    std::error_code ec;
    std::string zipname = name + "@" + version + ".zip";
    std::filesystem::path full = std::filesystem::path(outpath) / zipname;
    std::filesystem::remove(full);
    std::vector<std::pair<std::string, std::string>> files;
    if (!std::filesystem::exists(inpath, ec) || !std::filesystem::is_directory(inpath, ec)) {
        return false;
    }
    for (const auto& entry : std::filesystem::recursive_directory_iterator(inpath)) {
        std::string path = std::filesystem::relative(entry.path(), inpath).generic_string();
        if (entry.is_regular_file() && std::find(ignorelist.begin(), ignorelist.end(), path) == ignorelist.end()) {
            files.push_back({
                path,
                entry.path().string()
            });
        }
    }

    mz_zip_archive zip;
    memset(&zip, 0, sizeof(zip));
    if (!mz_zip_writer_init_file(&zip, full.string().c_str(), 0)) {
        mz_zip_error err = mz_zip_get_last_error(&zip);
        return 0;
    }

    for (const auto& path : files) {
        mz_bool ok = mz_zip_writer_add_file(&zip, path.first.c_str(), path.second.c_str(), NULL, 0, MZ_DEFAULT_LEVEL);
        if (!ok) {
            mz_zip_writer_end(&zip);
            return false;
        }
    }

    mz_zip_writer_finalize_archive(&zip);
    mz_zip_writer_end(&zip);
    return true;
}
bool m_Save(
const    std::string& name, 
const    std::string& version,
const    std::string& inpath,
const    std::string& outpath,
const    std::vector<std::string>& ignorelist,
const    std::string& commit) {
    std::error_code ec;
    std::string zipname = name + "@" + version + ".zip";
    std::filesystem::path full = std::filesystem::path(outpath) / zipname;
    std::filesystem::remove(full);
    std::vector<std::pair<std::string, std::string>> files;
    if (!std::filesystem::exists(inpath, ec) || !std::filesystem::is_directory(inpath, ec)) {
        return false;
    }
    std::filesystem::path meta = std::filesystem::path(inpath) / "metaVex.txt";
    std::ofstream outFile(meta);
    outFile << commit;
    outFile.close();
    for (const auto& entry : std::filesystem::recursive_directory_iterator(inpath)) {
        std::string path = std::filesystem::relative(entry.path(), inpath).generic_string();
        if (entry.is_regular_file() && std::find(ignorelist.begin(), ignorelist.end(), path) == ignorelist.end()) {
            files.push_back({
                path,
                entry.path().string()
            });
        }
    }

    mz_zip_archive zip;
    memset(&zip, 0, sizeof(zip));
    if (!mz_zip_writer_init_file(&zip, full.string().c_str(), 0)) {
        mz_zip_error err = mz_zip_get_last_error(&zip);
        return 0;
    }

    for (const auto& path : files) {
        mz_bool ok = mz_zip_writer_add_file(&zip, path.first.c_str(), path.second.c_str(), NULL, 0, MZ_DEFAULT_LEVEL);
        if (!ok) {
            mz_zip_writer_end(&zip);
            return false;
        }
    }
    std::filesystem::remove(meta);
    mz_zip_writer_finalize_archive(&zip);
    mz_zip_writer_end(&zip);
    return true;
}