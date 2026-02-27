/**
 * @file pckernel_test.cpp
 * @brief Tests for Point Cloud kernel - importers
 */

#include <gtest/gtest.h>
#include <string>
#include <memory>

// Include the point cloud importer headers (will be created)
#include <PointCloudImporter.h>

// Test data paths
const std::string TEST_DATA_DIR = "/home/tl/data/data";
const std::string TEST_STL_FILE = TEST_DATA_DIR + "/ScanTech.stl";
const std::string TEST_TXT_FILE = TEST_DATA_DIR + "/2Q16404Scan.txt";

// Test IPointCloudImporter interface
TEST(IPointCloudImporterTest, InterfaceExists)
{
    // Just verify the interface can be referenced
    EXPECT_TRUE(std::is_destructible<IPointCloudImporter>::value);
}

// Test StlPointCloudImporter
TEST(StlPointCloudImporterTest, Construction)
{
    StlPointCloudImporter importer;
    EXPECT_TRUE(true); // If we got here, construction works
}

TEST(StlPointCloudImporterTest, SupportsStlFormat)
{
    StlPointCloudImporter importer;
    EXPECT_TRUE(importer.SupportsFormat("stl"));
    EXPECT_TRUE(importer.SupportsFormat("STL"));
}

TEST(StlPointCloudImporterTest, DoesNotSupportOtherFormats)
{
    StlPointCloudImporter importer;
    EXPECT_FALSE(importer.SupportsFormat("txt"));
    EXPECT_FALSE(importer.SupportsFormat("ply"));
    EXPECT_FALSE(importer.SupportsFormat("pcd"));
}

TEST(StlPointCloudImporterTest, ImportValidFile)
{
    StlPointCloudImporter importer;
    PointCloudEntity entity = importer.Import(TEST_STL_FILE);

    // Check that cloud was imported
    EXPECT_NE(entity.GetCloud(), nullptr);
    EXPECT_GT(entity.GetCloud()->points.size(), 0);

    // Check that name was set from filename
    EXPECT_EQ(entity.GetName(), "ScanTech");
}

TEST(StlPointCloudImporterTest, ImportNonExistentFile)
{
    StlPointCloudImporter importer;
    EXPECT_THROW(importer.Import("/nonexistent/file.stl"), std::runtime_error);
}

// Test TxtImporter
TEST(TxtImporterTest, Construction)
{
    TxtImporter importer;
    EXPECT_TRUE(true);
}

TEST(TxtImporterTest, SupportsTxtFormat)
{
    TxtImporter importer;
    EXPECT_TRUE(importer.SupportsFormat("txt"));
    EXPECT_TRUE(importer.SupportsFormat("TXT"));
}

TEST(TxtImporterTest, DoesNotSupportOtherFormats)
{
    TxtImporter importer;
    EXPECT_FALSE(importer.SupportsFormat("stl"));
    EXPECT_FALSE(importer.SupportsFormat("ply"));
    EXPECT_FALSE(importer.SupportsFormat("pcd"));
}

TEST(TxtImporterTest, ImportValidFile)
{
    TxtImporter importer;
    PointCloudEntity entity = importer.Import(TEST_TXT_FILE);

    // Check that cloud was imported
    EXPECT_NE(entity.GetCloud(), nullptr);
    EXPECT_GT(entity.GetCloud()->points.size(), 0);

    // Check that name was set from filename
    EXPECT_EQ(entity.GetName(), "2Q16404Scan");
}

TEST(TxtImporterTest, ImportNonExistentFile)
{
    TxtImporter importer;
    EXPECT_THROW(importer.Import("/nonexistent/file.txt"), std::runtime_error);
}

// Test PlyImporter
TEST(PlyImporterTest, Construction)
{
    PlyImporter importer;
    EXPECT_TRUE(true);
}

TEST(PlyImporterTest, SupportsPlyFormat)
{
    PlyImporter importer;
    EXPECT_TRUE(importer.SupportsFormat("ply"));
    EXPECT_TRUE(importer.SupportsFormat("PLY"));
}

// Test PointCloudImporterFactory
TEST(PointCloudImporterFactoryTest, CreateStlImporter)
{
    auto importer = PointCloudImporterFactory::CreateImporter("stl");
    EXPECT_NE(importer, nullptr);
}

TEST(PointCloudImporterFactoryTest, CreateTxtImporter)
{
    auto importer = PointCloudImporterFactory::CreateImporter("txt");
    EXPECT_NE(importer, nullptr);
}

TEST(PointCloudImporterFactoryTest, CreatePlyImporter)
{
    auto importer = PointCloudImporterFactory::CreateImporter("ply");
    EXPECT_NE(importer, nullptr);
}

TEST(PointCloudImporterFactoryTest, CreateUnknownImporter)
{
    auto importer = PointCloudImporterFactory::CreateImporter("unknown");
    EXPECT_EQ(importer, nullptr);
}
