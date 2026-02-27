/**
 * @file PointCloudEntity.cpp
 * @brief Implementation of PointCloudEntity class
 */

#include <PointCloudEntity.h>

PointCloudEntity::PointCloudEntity()
    : cloud_(new pcl::PointCloud<pcl::PointXYZ>)
{
}

PointCloudEntity::PointCloudEntity(pcl::PointCloud<pcl::PointXYZ>::Ptr cloud)
    : cloud_(cloud)
{
}

std::string PointCloudEntity::GetName() const
{
    return name_;
}

void PointCloudEntity::SetName(const std::string& name)
{
    name_ = name;
}

pcl::PointCloud<pcl::PointXYZ>::Ptr PointCloudEntity::GetCloud() const
{
    return cloud_;
}

void PointCloudEntity::SetCloud(pcl::PointCloud<pcl::PointXYZ>::Ptr cloud)
{
    cloud_ = cloud;
}

Bnd_Box PointCloudEntity::GetBoundingBox() const
{
    return boundingBox_;
}

void PointCloudEntity::SetBoundingBox(const Bnd_Box& bbox)
{
    boundingBox_ = bbox;
}
