/**
 * @file entities_test.cpp
 * @brief Tests for Data entities - CadEntity and PointCloudEntity
 */

#include <gtest/gtest.h>
#include <TopoDS_Shape.hxx>
#include <Bnd_Box.hxx>
#include <pcl/point_cloud.h>
#include <pcl/point_types.h>

// Include the entity headers (will be created)
#include <CadEntity.h>
#include <PointCloudEntity.h>

// Test CadEntity - Basic construction and methods
TEST(CadEntityTest, Construction)
{
    // CadEntity should be constructible with default constructor
    CadEntity entity;
    EXPECT_TRUE(true); // If we got here, construction works
}

TEST(CadEntityTest, SetAndGetName)
{
    CadEntity entity;
    const std::string testName = "TestCAD";

    entity.SetName(testName);

    EXPECT_EQ(entity.GetName(), testName);
}

TEST(CadEntityTest, DefaultName)
{
    CadEntity entity;
    EXPECT_EQ(entity.GetName(), "");
}

TEST(CadEntityTest, SetAndGetShape)
{
    CadEntity entity;
    // TopoDS_Shape default constructed is null
    TopoDS_Shape shape;

    entity.SetShape(shape);

    // Check that shape is null (as expected)
    EXPECT_TRUE(entity.GetShape().IsNull());
}

TEST(CadEntityTest, GetBoundingBox)
{
    CadEntity entity;
    Bnd_Box bbox = entity.GetBoundingBox();

    // Default bbox should be empty
    EXPECT_TRUE(bbox.IsVoid());
}

// Test PointCloudEntity - Basic construction and methods
TEST(PointCloudEntityTest, Construction)
{
    PointCloudEntity entity;
    EXPECT_TRUE(true); // If we got here, construction works
}

TEST(PointCloudEntityTest, SetAndGetName)
{
    PointCloudEntity entity;
    const std::string testName = "TestPointCloud";

    entity.SetName(testName);

    EXPECT_EQ(entity.GetName(), testName);
}

TEST(PointCloudEntityTest, DefaultName)
{
    PointCloudEntity entity;
    EXPECT_EQ(entity.GetName(), "");
}

TEST(PointCloudEntityTest, SetAndGetCloud)
{
    PointCloudEntity entity;

    // Create a test point cloud
    pcl::PointCloud<pcl::PointXYZ>::Ptr cloud(new pcl::PointCloud<pcl::PointXYZ>);
    cloud->width = 10;
    cloud->height = 1;
    cloud->points.resize(10);

    entity.SetCloud(cloud);

    EXPECT_EQ(entity.GetCloud()->width, 10);
    EXPECT_EQ(entity.GetCloud()->height, 1);
    EXPECT_EQ(entity.GetCloud()->points.size(), 10);
}

TEST(PointCloudEntityTest, DefaultCloud)
{
    PointCloudEntity entity;
    // Default cloud should be empty but not null
    EXPECT_NE(entity.GetCloud(), nullptr);
    EXPECT_EQ(entity.GetCloud()->points.size(), 0);
}

TEST(PointCloudEntityTest, GetBoundingBox)
{
    PointCloudEntity entity;
    Bnd_Box bbox = entity.GetBoundingBox();

    // Default bbox should be empty
    EXPECT_TRUE(bbox.IsVoid());
}
