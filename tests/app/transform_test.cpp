/**
 * @file transform_test.cpp
 * @brief Tests for TransformService - entity transformation management
 */

#include <gtest/gtest.h>
#include <string>
#include <memory>
#include <Eigen/Dense>

// Include the TransformService header
#include <TransformService.h>

// Test TransformService construction
TEST(TransformServiceTest, Construction)
{
    TransformService service;
    EXPECT_TRUE(true);
}

// Test getting identity transform
TEST(TransformServiceTest, GetIdentityTransform)
{
    TransformService service;

    auto transform = service.GetTransform("entity-1");

    // Should return identity matrix
    EXPECT_TRUE(transform.isApprox(Eigen::Matrix4d::Identity()));
}

// Test setting and getting transform
TEST(TransformServiceTest, SetAndGetTransform)
{
    TransformService service;

    Eigen::Matrix4d transform = Eigen::Matrix4d::Identity();
    transform(0, 3) = 10.0;  // Translate X
    transform(1, 3) = 20.0;  // Translate Y
    transform(2, 3) = 30.0;  // Translate Z

    service.SetTransform("entity-1", transform);

    auto result = service.GetTransform("entity-1");
    EXPECT_TRUE(result.isApprox(transform));
}

// Test multiple entities
TEST(TransformServiceTest, MultipleEntities)
{
    TransformService service;

    Eigen::Matrix4d transform1 = Eigen::Matrix4d::Identity();
    transform1(0, 3) = 10.0;

    Eigen::Matrix4d transform2 = Eigen::Matrix4d::Identity();
    transform2(1, 3) = 20.0;

    service.SetTransform("entity-1", transform1);
    service.SetTransform("entity-2", transform2);

    EXPECT_TRUE(service.GetTransform("entity-1").isApprox(transform1));
    EXPECT_TRUE(service.GetTransform("entity-2").isApprox(transform2));
}

// Test has transform
TEST(TransformServiceTest, HasTransform)
{
    TransformService service;

    EXPECT_FALSE(service.HasTransform("entity-1"));

    Eigen::Matrix4d transform = Eigen::Matrix4d::Identity();
    service.SetTransform("entity-1", transform);

    EXPECT_TRUE(service.HasTransform("entity-1"));
}

// Test transform delta
TEST(TransformServiceTest, TransformDelta)
{
    TransformService service;

    Eigen::Matrix4d delta = Eigen::Matrix4d::Identity();
    delta(0, 3) = 5.0;  // Translate X by 5

    Eigen::Matrix4d original = Eigen::Matrix4d::Identity();
    original(0, 3) = 10.0;

    service.SetTransform("entity-1", original);

    Eigen::Matrix4d result = service.ApplyDelta("entity-1", delta);

    EXPECT_NEAR(result(0, 3), 15.0, 1e-6);
}

// Test preview mode
TEST(TransformServiceTest, PreviewMode)
{
    TransformService service;

    Eigen::Matrix4d transform = Eigen::Matrix4d::Identity();
    transform(0, 3) = 10.0;
    service.SetTransform("entity-1", transform);

    Eigen::Matrix4d preview = Eigen::Matrix4d::Identity();
    preview(0, 3) = 20.0;

    // Preview doesn't change actual transform
    auto actualBefore = service.GetTransform("entity-1");
    service.PreviewTransform("entity-1", preview);
    auto actualAfter = service.GetTransform("entity-1");

    EXPECT_TRUE(actualBefore.isApprox(actualAfter));
}

// Test commit transform
TEST(TransformServiceTest, CommitTransform)
{
    TransformService service;

    Eigen::Matrix4d transform = Eigen::Matrix4d::Identity();
    transform(0, 3) = 10.0;
    service.SetTransform("entity-1", transform);

    Eigen::Matrix4d newTransform = Eigen::Matrix4d::Identity();
    newTransform(0, 3) = 20.0;

    service.CommitTransform("entity-1", newTransform);

    auto result = service.GetTransform("entity-1");
    EXPECT_TRUE(result.isApprox(newTransform));
}

// Test reset transform
TEST(TransformServiceTest, ResetTransform)
{
    TransformService service;

    Eigen::Matrix4d transform = Eigen::Matrix4d::Identity();
    transform(0, 3) = 10.0;
    service.SetTransform("entity-1", transform);

    service.ResetTransform("entity-1");

    auto result = service.GetTransform("entity-1");
    EXPECT_TRUE(result.isApprox(Eigen::Matrix4d::Identity()));
}

// Test transform changed callback
TEST(TransformServiceTest, TransformChangedCallback)
{
    TransformService service;
    int callbackCount = 0;

    service.SetTransformChangedCallback([&callbackCount](const std::string& entityId) {
        callbackCount++;
    });

    Eigen::Matrix4d transform = Eigen::Matrix4d::Identity();
    service.SetTransform("entity-1", transform);
    EXPECT_EQ(callbackCount, 1);

    service.SetTransform("entity-1", transform);
    EXPECT_EQ(callbackCount, 1);  // No change, should not trigger

    service.CommitTransform("entity-1", transform);
    EXPECT_EQ(callbackCount, 2);
}
