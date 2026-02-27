/**
 * @file ImportService.h
 * @brief Unified import service for CAD and point cloud files
 */

#ifndef IMPORT_SERVICE_H
#define IMPORT_SERVICE_H

#include <string>
#include <vector>
#include <variant>
#include <memory>
#include <CadEntity.h>
#include <PointCloudEntity.h>
#include <CadImporter.h>
#include <PointCloudImporter.h>

/**
 * @class ImportService
 * @brief Unified service for importing CAD and point cloud files
 *
 * This service automatically detects the file type and delegates
 * to the appropriate importer.
 */
class ImportService
{
public:
    /**
     * @enum EntityType
     * @brief Type of imported entity
     */
    enum class EntityType {
        CAD,          ///< CAD geometry
        PointCloud    ///< Point cloud data
    };

    /**
     * @brief Default constructor
     */
    ImportService();

    /**
     * @brief Destructor
     */
    ~ImportService();

    /**
     * @brief Import a file and return the appropriate entity
     * @param filePath Path to the file to import
     * @return std::variant containing CadEntity or PointCloudEntity
     * @throws std::runtime_error if import fails
     */
    std::variant<CadEntity, PointCloudEntity> Import(const std::string& filePath);

    /**
     * @brief Detect the type of entity for a given file
     * @param filePath Path to the file
     * @return EntityType (CAD or PointCloud)
     */
    EntityType DetectType(const std::string& filePath) const;

    /**
     * @brief Get list of all supported file formats
     * @return Vector of supported extensions
     */
    std::vector<std::string> GetSupportedFormats() const;

private:
    /**
     * @brief Get file extension from path
     * @param filePath Path to the file
     * @return Lowercase extension without dot
     */
    std::string GetExtension(const std::string& filePath) const;

    // CAD importers
    std::unique_ptr<ICadImporter> stepImporter_;
    std::unique_ptr<ICadImporter> igesImporter_;
    std::unique_ptr<ICadImporter> stlCadImporter_;

    // Point cloud importers
    std::unique_ptr<IPointCloudImporter> stlPcImporter_;
    std::unique_ptr<IPointCloudImporter> txtImporter_;
    std::unique_ptr<IPointCloudImporter> plyImporter_;
};

#endif // IMPORT_SERVICE_H
