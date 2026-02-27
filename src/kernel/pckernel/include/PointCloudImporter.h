/**
 * @file PointCloudImporter.h
 * @brief Point cloud file importers for STL, TXT, PLY, and PCD formats
 */

#ifndef POINT_CLOUD_IMPORTER_H
#define POINT_CLOUD_IMPORTER_H

#include <string>
#include <memory>
#include <pcl/point_cloud.h>
#include <pcl/point_types.h>
#include <Bnd_Box.hxx>
#include <PointCloudEntity.h>

/**
 * @class IPointCloudImporter
 * @brief Interface for point cloud file importers
 */
class IPointCloudImporter
{
public:
    virtual ~IPointCloudImporter() = default;

    /**
     * @brief Import a point cloud file
     * @param filePath Path to the point cloud file
     * @return PointCloudEntity containing the imported point cloud
     * @throws std::runtime_error if import fails
     */
    virtual PointCloudEntity Import(const std::string& filePath) = 0;

    /**
     * @brief Check if this importer supports a file format
     * @param ext File extension (without dot)
     * @return true if the format is supported
     */
    virtual bool SupportsFormat(const std::string& ext) const = 0;
};

/**
 * @class StlPointCloudImporter
 * @brief Importer for STL files (point cloud mode)
 */
class StlPointCloudImporter : public IPointCloudImporter
{
public:
    StlPointCloudImporter() = default;
    ~StlPointCloudImporter() override = default;

    PointCloudEntity Import(const std::string& filePath) override;
    bool SupportsFormat(const std::string& ext) const override;

private:
    std::string ExtractFileName(const std::string& filePath) const;
    Bnd_Box ComputeBoundingBox(pcl::PointCloud<pcl::PointXYZ>::Ptr cloud) const;
};

/**
 * @class TxtImporter
 * @brief Importer for ASCII TXT point cloud files
 */
class TxtImporter : public IPointCloudImporter
{
public:
    TxtImporter() = default;
    ~TxtImporter() override = default;

    PointCloudEntity Import(const std::string& filePath) override;
    bool SupportsFormat(const std::string& ext) const override;

private:
    std::string ExtractFileName(const std::string& filePath) const;
    Bnd_Box ComputeBoundingBox(pcl::PointCloud<pcl::PointXYZ>::Ptr cloud) const;
};

/**
 * @class PlyImporter
 * @brief Importer for PLY files
 */
class PlyImporter : public IPointCloudImporter
{
public:
    PlyImporter() = default;
    ~PlyImporter() override = default;

    PointCloudEntity Import(const std::string& filePath) override;
    bool SupportsFormat(const std::string& ext) const override;

private:
    std::string ExtractFileName(const std::string& filePath) const;
};

/**
 * @class PointCloudImporterFactory
 * @brief Factory for creating point cloud importers based on file extension
 */
class PointCloudImporterFactory
{
public:
    /**
     * @brief Create an importer for the given file extension
     * @param ext File extension (without dot)
     * @return Unique pointer to the importer, or nullptr if not supported
     */
    static std::unique_ptr<IPointCloudImporter> CreateImporter(const std::string& ext);
};

#endif // POINT_CLOUD_IMPORTER_H
