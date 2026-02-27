/**
 * @file services_test.cpp
 * @brief Tests for Application services - ImportService
 */

#include <gtest/gtest.h>
#include <string>
#include <variant>
#include <memory>

// Include the ImportService header (will be created)
#include <ImportService.h>

// Test data paths
const std::string TEST_DATA_DIR = "/home/tl/data/data";
const std::string TEST_STEP_FILE = TEST_DATA_DIR + "/ScanTech_CAD.step";
const std::string TEST_STL_PC_FILE = TEST_DATA_DIR + "/ScanTech.stl";
const std::string TEST_TXT_FILE = TEST_DATA_DIR + "/2Q16404Scan.txt";

// Test ImportService
TEST(ImportServiceTest, Construction)
{
    ImportService service;
    EXPECT_TRUE(true);
}

TEST(ImportServiceTest, DetectCadType)
{
    ImportService service;
    EXPECT_EQ(service.DetectType(TEST_STEP_FILE), ImportService::EntityType::CAD);
}

TEST(ImportServiceTest, DetectPointCloudType)
{
    ImportService service;
    EXPECT_EQ(service.DetectType(TEST_TXT_FILE), ImportService::EntityType::PointCloud);
}

TEST(ImportServiceTest, DetectStlCadType)
{
    ImportService service;
    EXPECT_EQ(service.DetectType(TEST_STL_PC_FILE), ImportService::EntityType::PointCloud);
}

TEST(ImportServiceTest, ImportCadFile)
{
    ImportService service;
    auto result = service.Import(TEST_STEP_FILE);

    EXPECT_TRUE(std::holds_alternative<CadEntity>(result));

    const auto& entity = std::get<CadEntity>(result);
    EXPECT_FALSE(entity.GetShape().IsNull());
    EXPECT_EQ(entity.GetName(), "ScanTech_CAD");
}

TEST(ImportServiceTest, ImportPointCloudFile)
{
    ImportService service;
    auto result = service.Import(TEST_TXT_FILE);

    EXPECT_TRUE(std::holds_alternative<PointCloudEntity>(result));

    const auto& entity = std::get<PointCloudEntity>(result);
    EXPECT_NE(entity.GetCloud(), nullptr);
    EXPECT_GT(entity.GetCloud()->points.size(), 0);
    EXPECT_EQ(entity.GetName(), "2Q16404Scan");
}

TEST(ImportServiceTest, GetSupportedFormats)
{
    ImportService service;
    auto formats = service.GetSupportedFormats();

    // Should contain both CAD and point cloud formats
    EXPECT_GT(formats.size(), 0);

    // Check for some expected formats
    bool hasStep = false;
    bool hasTxt = false;
    bool hasStl = false;

    for (const auto& fmt : formats) {
        if (fmt == "step" || fmt == "stp") hasStep = true;
        if (fmt == "txt") hasTxt = true;
        if (fmt == "stl") hasStl = true;
    }

    EXPECT_TRUE(hasStep);
    EXPECT_TRUE(hasTxt);
    EXPECT_TRUE(hasStl);
}

TEST(ImportServiceTest, ImportNonExistentFile)
{
    ImportService service;
    EXPECT_THROW(service.Import("/nonexistent/file.step"), std::runtime_error);
}
