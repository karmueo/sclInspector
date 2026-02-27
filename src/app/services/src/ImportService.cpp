/**
 * @file ImportService.cpp
 * @brief Implementation of ImportService
 */

#include <ImportService.h>
#include <filesystem>
#include <algorithm>
#include <cctype>

namespace {

// Helper to convert string to lowercase
std::string ToLower(const std::string& str)
{
    std::string result = str;
    std::transform(result.begin(), result.end(), result.begin(),
                   [](unsigned char c) { return std::tolower(c); });
    return result;
}

// Extract extension from path
std::string GetExtension(const std::string& filePath)
{
    std::filesystem::path path(filePath);
    std::string ext = path.extension().string();

    // Remove leading dot
    if (!ext.empty() && ext[0] == '.') {
        ext = ext.substr(1);
    }

    return ToLower(ext);
}

} // anonymous namespace

// ==================== ImportService ====================

ImportService::ImportService()
{
    // Initialize CAD importers
    stepImporter_ = std::make_unique<StepImporter>();
    igesImporter_ = std::make_unique<IgesImporter>();
    stlCadImporter_ = std::make_unique<StlCadImporter>();

    // Initialize point cloud importers
    stlPcImporter_ = std::make_unique<StlPointCloudImporter>();
    txtImporter_ = std::make_unique<TxtImporter>();
    plyImporter_ = std::make_unique<PlyImporter>();
}

ImportService::~ImportService() = default;

std::variant<CadEntity, PointCloudEntity> ImportService::Import(const std::string& filePath)
{
    EntityType type = DetectType(filePath);

    if (type == EntityType::CAD) {
        // Try each CAD importer
        std::string ext = GetExtension(filePath);

        if (stepImporter_->SupportsFormat(ext)) {
            return stepImporter_->Import(filePath);
        }
        else if (igesImporter_->SupportsFormat(ext)) {
            return igesImporter_->Import(filePath);
        }
        else if (stlCadImporter_->SupportsFormat(ext)) {
            return stlCadImporter_->Import(filePath);
        }

        throw std::runtime_error("Unsupported CAD format: " + ext);
    }
    else {
        // Try each point cloud importer
        std::string ext = GetExtension(filePath);

        if (stlPcImporter_->SupportsFormat(ext)) {
            return stlPcImporter_->Import(filePath);
        }
        else if (txtImporter_->SupportsFormat(ext)) {
            return txtImporter_->Import(filePath);
        }
        else if (plyImporter_->SupportsFormat(ext)) {
            return plyImporter_->Import(filePath);
        }

        throw std::runtime_error("Unsupported point cloud format: " + ext);
    }
}

ImportService::EntityType ImportService::DetectType(const std::string& filePath) const
{
    std::string ext = GetExtension(filePath);

    // CAD formats
    if (ext == "step" || ext == "stp" || ext == "iges" || ext == "igs") {
        return EntityType::CAD;
    }

    // Point cloud formats
    // Note: STL can be both CAD mesh and point cloud
    // We'll default to point cloud for STL as it's more common
    if (ext == "stl" || ext == "txt" || ext == "ply" || ext == "pcd") {
        return EntityType::PointCloud;
    }

    // Unknown format - try to detect from CAD importers first
    if (stepImporter_->SupportsFormat(ext) || igesImporter_->SupportsFormat(ext)) {
        return EntityType::CAD;
    }

    // Default to point cloud
    return EntityType::PointCloud;
}

std::vector<std::string> ImportService::GetSupportedFormats() const
{
    std::vector<std::string> formats;

    // CAD formats
    formats.push_back("step");
    formats.push_back("stp");
    formats.push_back("iges");
    formats.push_back("igs");
    formats.push_back("stl");  // Can be both

    // Point cloud formats
    formats.push_back("txt");
    formats.push_back("ply");
    formats.push_back("pcd");

    return formats;
}

std::string ImportService::GetExtension(const std::string& filePath) const
{
    return ::GetExtension(filePath);
}
