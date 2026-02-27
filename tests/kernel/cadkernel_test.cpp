/**
 * @file cadkernel_test.cpp
 * @brief Tests for CAD kernel - CAD importers
 */

#include <gtest/gtest.h>
#include <string>
#include <memory>

// Include the CAD importer headers (will be created)
#include <CadImporter.h>

// Test data paths
const std::string TEST_DATA_DIR = "/home/tl/data/data";
const std::string TEST_STEP_FILE = TEST_DATA_DIR + "/ScanTech_CAD.step";
const std::string TEST_STEP_FILE2 = TEST_DATA_DIR + "/2Q16404槽楔.STEP";

// Test ICadImporter interface
TEST(ICadImporterTest, InterfaceExists)
{
    // Just verify the interface can be referenced
    EXPECT_TRUE(std::is_destructible<ICadImporter>::value);
}

// Test StepImporter
TEST(StepImporterTest, Construction)
{
    StepImporter importer;
    EXPECT_TRUE(true); // If we got here, construction works
}

TEST(StepImporterTest, SupportsStepFormat)
{
    StepImporter importer;
    EXPECT_TRUE(importer.SupportsFormat("step"));
    EXPECT_TRUE(importer.SupportsFormat("stp"));
    EXPECT_TRUE(importer.SupportsFormat("STEP"));
    EXPECT_TRUE(importer.SupportsFormat("STP"));
}

TEST(StepImporterTest, DoesNotSupportOtherFormats)
{
    StepImporter importer;
    EXPECT_FALSE(importer.SupportsFormat("iges"));
    EXPECT_FALSE(importer.SupportsFormat("igs"));
    EXPECT_FALSE(importer.SupportsFormat("stl"));
    EXPECT_FALSE(importer.SupportsFormat("obj"));
}

TEST(StepImporterTest, ImportValidFile)
{
    StepImporter importer;
    CadEntity entity = importer.Import(TEST_STEP_FILE);

    // Check that shape was imported
    EXPECT_FALSE(entity.GetShape().IsNull());

    // Check that name was set from filename
    EXPECT_EQ(entity.GetName(), "ScanTech_CAD");
}

TEST(StepImporterTest, ImportSecondFile)
{
    StepImporter importer;
    CadEntity entity = importer.Import(TEST_STEP_FILE2);

    // Check that shape was imported
    EXPECT_FALSE(entity.GetShape().IsNull());

    // Check that name was set from filename
    EXPECT_EQ(entity.GetName(), "2Q16404槽楔");
}

TEST(StepImporterTest, ImportNonExistentFile)
{
    StepImporter importer;
    EXPECT_THROW(importer.Import("/nonexistent/file.step"), std::runtime_error);
}

// Test IgesImporter
TEST(IgesImporterTest, Construction)
{
    IgesImporter importer;
    EXPECT_TRUE(true);
}

TEST(IgesImporterTest, SupportsIgesFormat)
{
    IgesImporter importer;
    EXPECT_TRUE(importer.SupportsFormat("iges"));
    EXPECT_TRUE(importer.SupportsFormat("igs"));
    EXPECT_TRUE(importer.SupportsFormat("IGES"));
    EXPECT_TRUE(importer.SupportsFormat("IGS"));
}

// Test StlImporter (CAD mode)
TEST(StlCadImporterTest, Construction)
{
    StlCadImporter importer;
    EXPECT_TRUE(true);
}

TEST(StlCadImporterTest, SupportsStlFormat)
{
    StlCadImporter importer;
    EXPECT_TRUE(importer.SupportsFormat("stl"));
    EXPECT_TRUE(importer.SupportsFormat("STL"));
}

// Test CadImporterFactory
TEST(CadImporterFactoryTest, CreateStepImporter)
{
    auto importer = CadImporterFactory::CreateImporter("step");
    EXPECT_NE(importer, nullptr);
}

TEST(CadImporterFactoryTest, CreateIgesImporter)
{
    auto importer = CadImporterFactory::CreateImporter("iges");
    EXPECT_NE(importer, nullptr);
}

TEST(CadImporterFactoryTest, CreateStlImporter)
{
    auto importer = CadImporterFactory::CreateImporter("stl");
    EXPECT_NE(importer, nullptr);
}

TEST(CadImporterFactoryTest, CreateUnknownImporter)
{
    auto importer = CadImporterFactory::CreateImporter("unknown");
    EXPECT_EQ(importer, nullptr);
}
