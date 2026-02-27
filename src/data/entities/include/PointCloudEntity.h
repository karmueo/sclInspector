/**
 * @file PointCloudEntity.h
 * @brief Point cloud entity class for storing imported point cloud data
 */

#ifndef POINT_CLOUD_ENTITY_H
#define POINT_CLOUD_ENTITY_H

#include <string>
#include <Bnd_Box.hxx>
#include <pcl/point_cloud.h>
#include <pcl/point_types.h>

/**
 * @class PointCloudEntity
 * @brief Represents a point cloud entity imported from STL/TXT/PLY/PCD
 *
 * This class stores the point cloud data and metadata for imported point clouds.
 */
class PointCloudEntity
{
public:
    /**
     * @brief Default constructor
     */
    PointCloudEntity();

    /**
     * @brief Constructor with point cloud
     * @param cloud The point cloud pointer
     */
    explicit PointCloudEntity(pcl::PointCloud<pcl::PointXYZ>::Ptr cloud);

    /**
     * @brief Destructor
     */
    ~PointCloudEntity() = default;

    /**
     * @brief Copy constructor
     */
    PointCloudEntity(const PointCloudEntity&) = default;

    /**
     * @brief Move constructor
     */
    PointCloudEntity(PointCloudEntity&&) = default;

    /**
     * @brief Copy assignment
     */
    PointCloudEntity& operator=(const PointCloudEntity&) = default;

    /**
     * @brief Move assignment
     */
    PointCloudEntity& operator=(PointCloudEntity&&) = default;

    /**
     * @brief Get the name of the point cloud entity
     * @return The name string
     */
    std::string GetName() const;

    /**
     * @brief Set the name of the point cloud entity
     * @param name The name to set
     */
    void SetName(const std::string& name);

    /**
     * @brief Get the point cloud
     * @return Shared pointer to the point cloud
     */
    pcl::PointCloud<pcl::PointXYZ>::Ptr GetCloud() const;

    /**
     * @brief Set the point cloud
     * @param cloud Shared pointer to the point cloud
     */
    void SetCloud(pcl::PointCloud<pcl::PointXYZ>::Ptr cloud);

    /**
     * @brief Get the bounding box
     * @return The bounding box
     */
    Bnd_Box GetBoundingBox() const;

    /**
     * @brief Set the bounding box
     * @param bbox The bounding box to set
     */
    void SetBoundingBox(const Bnd_Box& bbox);

private:
    std::string name_;                                              ///< Name of the point cloud entity
    pcl::PointCloud<pcl::PointXYZ>::Ptr cloud_;                    ///< Point cloud data
    Bnd_Box boundingBox_;                                           ///< Bounding box
};

#endif // POINT_CLOUD_ENTITY_H
