/**
 * @file PointCloudImporter.cpp
 * @brief Implementation of point cloud file importers
 */

#include <PointCloudImporter.h>
#include <pcl/io/pcd_io.h>
#include <pcl/io/ply_io.h>
#include <pcl/io/vtk_lib_io.h>
#include <pcl/conversions.h>
#include <gp_Pnt.hxx>

#include <filesystem>
#include <fstream>
#include <sstream>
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

// Extract filename without extension from path
std::string ExtractBaseName(const std::string& filePath)
{
    std::filesystem::path path(filePath);
    std::string stem = path.stem().string();
    return stem;
}

} // anonymous namespace

// ==================== StlPointCloudImporter ====================

PointCloudEntity StlPointCloudImporter::Import(const std::string& filePath)
{
    pcl::PointCloud<pcl::PointXYZ>::Ptr cloud(new pcl::PointCloud<pcl::PointXYZ>);

    // Read STL file as polygon mesh
    pcl::PolygonMesh mesh;
    int result = pcl::io::loadPolygonFileSTL(filePath, mesh);

    if (result == 0) {
        throw std::runtime_error("Failed to read STL file: " + filePath);
    }

    // Convert mesh to point cloud
    pcl::fromPCLPointCloud2(mesh.cloud, *cloud);

    if (cloud->points.empty()) {
        throw std::runtime_error("No points found in STL file: " + filePath);
    }

    // Compute bounding box
    Bnd_Box bbox = ComputeBoundingBox(cloud);

    // Create entity
    PointCloudEntity entity(cloud);
    entity.SetName(ExtractFileName(filePath));
    entity.SetBoundingBox(bbox);

    return entity;
}

bool StlPointCloudImporter::SupportsFormat(const std::string& ext) const
{
    std::string lower = ToLower(ext);
    return lower == "stl";
}

std::string StlPointCloudImporter::ExtractFileName(const std::string& filePath) const
{
    return ExtractBaseName(filePath);
}

Bnd_Box StlPointCloudImporter::ComputeBoundingBox(pcl::PointCloud<pcl::PointXYZ>::Ptr cloud) const
{
    Bnd_Box bbox;
    bbox.SetVoid();

    if (cloud->points.empty()) {
        return bbox;
    }

    double xmin = cloud->points[0].x;
    double ymin = cloud->points[0].y;
    double zmin = cloud->points[0].z;
    double xmax = xmin;
    double ymax = ymin;
    double zmax = zmin;

    for (const auto& point : cloud->points) {
        if (point.x < xmin) xmin = point.x;
        if (point.x > xmax) xmax = point.x;
        if (point.y < ymin) ymin = point.y;
        if (point.y > ymax) ymax = point.y;
        if (point.z < zmin) zmin = point.z;
        if (point.z > zmax) zmax = point.z;
    }

    bbox.Set(gp_Pnt(xmin, ymin, zmin));
    bbox.Set(gp_Pnt(xmax, ymax, zmax));
    return bbox;
}

// ==================== TxtImporter ====================

PointCloudEntity TxtImporter::Import(const std::string& filePath)
{
    pcl::PointCloud<pcl::PointXYZ>::Ptr cloud(new pcl::PointCloud<pcl::PointXYZ>);

    std::ifstream file(filePath);
    if (!file.is_open()) {
        throw std::runtime_error("Failed to open TXT file: " + filePath);
    }

    std::string line;
    while (std::getline(file, line)) {
        // Skip empty lines
        if (line.empty() || line.find_first_not_of(" \t\r\n") == std::string::npos) {
            continue;
        }

        std::istringstream iss(line);
        float x, y, z;

        // Try to read x, y, z coordinates
        if (!(iss >> x >> y >> z)) {
            continue; // Skip invalid lines
        }

        cloud->points.emplace_back(x, y, z);
    }

    file.close();

    if (cloud->points.empty()) {
        throw std::runtime_error("No points found in TXT file: " + filePath);
    }

    cloud->width = static_cast<uint32_t>(cloud->points.size());
    cloud->height = 1;
    cloud->is_dense = true;

    // Compute bounding box
    Bnd_Box bbox = ComputeBoundingBox(cloud);

    // Create entity
    PointCloudEntity entity(cloud);
    entity.SetName(ExtractFileName(filePath));
    entity.SetBoundingBox(bbox);

    return entity;
}

bool TxtImporter::SupportsFormat(const std::string& ext) const
{
    std::string lower = ToLower(ext);
    return lower == "txt";
}

std::string TxtImporter::ExtractFileName(const std::string& filePath) const
{
    return ExtractBaseName(filePath);
}

Bnd_Box TxtImporter::ComputeBoundingBox(pcl::PointCloud<pcl::PointXYZ>::Ptr cloud) const
{
    Bnd_Box bbox;
    bbox.SetVoid();

    if (cloud->points.empty()) {
        return bbox;
    }

    double xmin = cloud->points[0].x;
    double ymin = cloud->points[0].y;
    double zmin = cloud->points[0].z;
    double xmax = xmin;
    double ymax = ymin;
    double zmax = zmin;

    for (const auto& point : cloud->points) {
        if (point.x < xmin) xmin = point.x;
        if (point.x > xmax) xmax = point.x;
        if (point.y < ymin) ymin = point.y;
        if (point.y > ymax) ymax = point.y;
        if (point.z < zmin) zmin = point.z;
        if (point.z > zmax) zmax = point.z;
    }

    bbox.Set(gp_Pnt(xmin, ymin, zmin));
    bbox.Set(gp_Pnt(xmax, ymax, zmax));
    return bbox;
}

// ==================== PlyImporter ====================

PointCloudEntity PlyImporter::Import(const std::string& filePath)
{
    pcl::PointCloud<pcl::PointXYZ>::Ptr cloud(new pcl::PointCloud<pcl::PointXYZ>);

    // Read PLY file
    int result = pcl::io::loadPLYFile(filePath, *cloud);

    if (result < 0) {
        throw std::runtime_error("Failed to read PLY file: " + filePath);
    }

    if (cloud->points.empty()) {
        throw std::runtime_error("No points found in PLY file: " + filePath);
    }

    // Create entity
    PointCloudEntity entity(cloud);
    entity.SetName(ExtractFileName(filePath));

    return entity;
}

bool PlyImporter::SupportsFormat(const std::string& ext) const
{
    std::string lower = ToLower(ext);
    return lower == "ply";
}

std::string PlyImporter::ExtractFileName(const std::string& filePath) const
{
    return ExtractBaseName(filePath);
}

// ==================== PointCloudImporterFactory ====================

std::unique_ptr<IPointCloudImporter> PointCloudImporterFactory::CreateImporter(const std::string& ext)
{
    std::string lower = ToLower(ext);

    if (lower == "stl") {
        return std::make_unique<StlPointCloudImporter>();
    }
    else if (lower == "txt") {
        return std::make_unique<TxtImporter>();
    }
    else if (lower == "ply") {
        return std::make_unique<PlyImporter>();
    }

    return nullptr;
}
