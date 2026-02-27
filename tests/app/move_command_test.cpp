/**
 * @file move_command_test.cpp
 * @brief Tests for CmdMoveEntity command
 */

#include <gtest/gtest.h>
#include <string>
#include <memory>
#include <Eigen/Dense>

// Include the CmdMoveEntity header
#include <CmdMoveEntity.h>
#include <TransformService.h>
#include <SelectionService.h>

// Test CmdMoveEntity construction
TEST(CmdMoveEntityTest, Construction)
{
    TransformService transformService;
    SelectionService selectionService;

    Eigen::Matrix4d delta = Eigen::Matrix4d::Identity();
    delta(0, 3) = 10.0;

    CmdMoveEntity cmd("entity-1", delta, &transformService, &selectionService);

    EXPECT_EQ(cmd.GetName(), "Move Entity");
}

// Test command execution
TEST(CmdMoveEntityTest, Execute)
{
    TransformService transformService;
    SelectionService selectionService;

    Eigen::Matrix4d delta = Eigen::Matrix4d::Identity();
    delta(0, 3) = 10.0;

    CmdMoveEntity cmd("entity-1", delta, &transformService, &selectionService);

    bool result = cmd.Execute();

    EXPECT_TRUE(result);

    // Verify transform was applied
    auto transform = transformService.GetTransform("entity-1");
    EXPECT_NEAR(transform(0, 3), 10.0, 1e-6);
}

// Test undo
TEST(CmdMoveEntityTest, Undo)
{
    TransformService transformService;
    SelectionService selectionService;

    Eigen::Matrix4d delta = Eigen::Matrix4d::Identity();
    delta(0, 3) = 10.0;

    CmdMoveEntity cmd("entity-1", delta, &transformService, &selectionService);

    cmd.Execute();
    bool undoResult = cmd.Undo();

    EXPECT_TRUE(undoResult);

    // Verify transform was reverted
    auto transform = transformService.GetTransform("entity-1");
    EXPECT_NEAR(transform(0, 3), 0.0, 1e-6);
}

// Test redo
TEST(CmdMoveEntityTest, Redo)
{
    TransformService transformService;
    SelectionService selectionService;

    Eigen::Matrix4d delta = Eigen::Matrix4d::Identity();
    delta(0, 3) = 10.0;

    CmdMoveEntity cmd("entity-1", delta, &transformService, &selectionService);

    cmd.Execute();
    cmd.Undo();
    bool redoResult = cmd.Redo();

    EXPECT_TRUE(redoResult);

    // Verify transform was reapplied
    auto transform = transformService.GetTransform("entity-1");
    EXPECT_NEAR(transform(0, 3), 10.0, 1e-6);
}

// Test multiple moves are additive
TEST(CmdMoveEntityTest, MultipleMoves)
{
    TransformService transformService;
    SelectionService selectionService;

    Eigen::Matrix4d delta1 = Eigen::Matrix4d::Identity();
    delta1(0, 3) = 10.0;

    Eigen::Matrix4d delta2 = Eigen::Matrix4d::Identity();
    delta2(0, 3) = 5.0;

    CmdMoveEntity cmd1("entity-1", delta1, &transformService, &selectionService);
    CmdMoveEntity cmd2("entity-1", delta2, &transformService, &selectionService);

    cmd1.Execute();
    cmd2.Execute();

    // Total should be 15.0
    auto transform = transformService.GetTransform("entity-1");
    EXPECT_NEAR(transform(0, 3), 15.0, 1e-6);
}

// Test undo restores original position
TEST(CmdMoveEntityTest, UndoRestoresOriginal)
{
    TransformService transformService;
    SelectionService selectionService;

    // Set initial transform
    Eigen::Matrix4d initial = Eigen::Matrix4d::Identity();
    initial(1, 3) = 100.0;  // Y = 100
    transformService.SetTransform("entity-1", initial);

    Eigen::Matrix4d delta = Eigen::Matrix4d::Identity();
    delta(0, 3) = 10.0;

    CmdMoveEntity cmd("entity-1", delta, &transformService, &selectionService);
    cmd.Execute();
    cmd.Undo();

    // Should restore to original
    auto transform = transformService.GetTransform("entity-1");
    EXPECT_NEAR(transform(1, 3), 100.0, 1e-6);
    EXPECT_NEAR(transform(0, 3), 0.0, 1e-6);
}
