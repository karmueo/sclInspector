/**
 * @file drag_handler_test.cpp
 * @brief Tests for DragInteractionHandler and related components
 */

#include <gtest/gtest.h>
#include <Eigen/Dense>

// Include headers
#include <AxisConstraintSolver.h>
#include <SnapCalculator.h>
#include <DragInteractionHandler.h>
#include <TransformService.h>
#include <SelectionService.h>
#include <CommandManager.h>

// Test AxisConstraintSolver
TEST(AxisConstraintSolverTest, ApplyXConstraint)
{
    AxisConstraintSolver solver;

    Eigen::Vector3d delta(10.0, 5.0, 3.0);
    Eigen::Vector3d result = solver.Apply(delta, AxisConstraint::X);

    EXPECT_DOUBLE_EQ(result.x(), 10.0);
    EXPECT_DOUBLE_EQ(result.y(), 0.0);
    EXPECT_DOUBLE_EQ(result.z(), 0.0);
}

TEST(AxisConstraintSolverTest, ApplyYConstraint)
{
    AxisConstraintSolver solver;

    Eigen::Vector3d delta(10.0, 5.0, 3.0);
    Eigen::Vector3d result = solver.Apply(delta, AxisConstraint::Y);

    EXPECT_DOUBLE_EQ(result.x(), 0.0);
    EXPECT_DOUBLE_EQ(result.y(), 5.0);
    EXPECT_DOUBLE_EQ(result.z(), 0.0);
}

TEST(AxisConstraintSolverTest, ApplyZConstraint)
{
    AxisConstraintSolver solver;

    Eigen::Vector3d delta(10.0, 5.0, 3.0);
    Eigen::Vector3d result = solver.Apply(delta, AxisConstraint::Z);

    EXPECT_DOUBLE_EQ(result.x(), 0.0);
    EXPECT_DOUBLE_EQ(result.y(), 0.0);
    EXPECT_DOUBLE_EQ(result.z(), 3.0);
}

TEST(AxisConstraintSolverTest, ApplyFreeConstraint)
{
    AxisConstraintSolver solver;

    Eigen::Vector3d delta(10.0, 5.0, 3.0);
    Eigen::Vector3d result = solver.Apply(delta, AxisConstraint::Free);

    EXPECT_DOUBLE_EQ(result.x(), 10.0);
    EXPECT_DOUBLE_EQ(result.y(), 5.0);
    EXPECT_DOUBLE_EQ(result.z(), 3.0);
}

// Test SnapCalculator
TEST(SnapCalculatorTest, SnapDisabled)
{
    SnapCalculator calculator;
    calculator.SetEnabled(false);
    calculator.SetStep(1.0);

    double result = calculator.Snap(3.7);
    EXPECT_DOUBLE_EQ(result, 3.7);
}

TEST(SnapCalculatorTest, SnapEnabled)
{
    SnapCalculator calculator;
    calculator.SetEnabled(true);
    calculator.SetStep(1.0);

    double result = calculator.Snap(3.7);
    EXPECT_DOUBLE_EQ(result, 4.0);
}

TEST(SnapCalculatorTest, SnapNegative)
{
    SnapCalculator calculator;
    calculator.SetEnabled(true);
    calculator.SetStep(1.0);

    double result = calculator.Snap(-3.7);
    EXPECT_DOUBLE_EQ(result, -4.0);
}

TEST(SnapCalculatorTest, SnapVector)
{
    SnapCalculator calculator;
    calculator.SetEnabled(true);
    calculator.SetStep(1.0);

    Eigen::Vector3d input(3.7, 2.3, -1.8);
    Eigen::Vector3d result = calculator.Snap(input);

    EXPECT_DOUBLE_EQ(result.x(), 4.0);
    EXPECT_DOUBLE_EQ(result.y(), 2.0);
    EXPECT_DOUBLE_EQ(result.z(), -2.0);
}

TEST(SnapCalculatorTest, SnapDelta)
{
    SnapCalculator calculator;
    calculator.SetEnabled(true);
    calculator.SetStep(1.0);

    Eigen::Vector3d current(1.0, 1.0, 1.0);
    Eigen::Vector3d delta(0.8, 0.4, 0.9);

    Eigen::Vector3d result = calculator.SnapDelta(current, delta);

    // Target would be (1.8, 1.4, 1.9) -> snaps to (2, 1, 2)
    // Delta becomes (2-1, 1-1, 2-1) = (1, 0, 1)
    EXPECT_DOUBLE_EQ(result.x(), 1.0);
    EXPECT_DOUBLE_EQ(result.y(), 0.0);
    EXPECT_DOUBLE_EQ(result.z(), 1.0);
}

// Test DragInteractionHandler
TEST(DragInteractionHandlerTest, Construction)
{
    TransformService transformService;
    SelectionService selectionService;
    CommandManager commandManager;

    DragInteractionHandler handler(&transformService, &selectionService, &commandManager);

    EXPECT_FALSE(handler.IsDragging());
}

TEST(DragInteractionHandlerTest, StartDrag)
{
    TransformService transformService;
    SelectionService selectionService;
    CommandManager commandManager;

    DragInteractionHandler handler(&transformService, &selectionService, &commandManager);

    Eigen::Vector3d start(0.0, 0.0, 0.0);
    Eigen::Vector3d current(10.0, 0.0, 0.0);

    handler.StartDrag("entity-1", start, current);

    EXPECT_TRUE(handler.IsDragging());
    EXPECT_EQ(handler.GetDraggedEntityId(), "entity-1");
}

TEST(DragInteractionHandlerTest, DragMovement)
{
    TransformService transformService;
    SelectionService selectionService;
    CommandManager commandManager;

    DragInteractionHandler handler(&transformService, &selectionService, &commandManager);

    // Set initial transform
    Eigen::Matrix4d initial = Eigen::Matrix4d::Identity();
    transformService.SetTransform("entity-1", initial);

    Eigen::Vector3d start(0.0, 0.0, 0.0);
    Eigen::Vector3d current1(10.0, 0.0, 0.0);
    Eigen::Vector3d current2(20.0, 0.0, 0.0);

    handler.StartDrag("entity-1", start, current1);
    handler.UpdateDrag(current2);

    // Check preview transform - now it's absolute delta from start point
    // current2 - start = (20,0,0) - (0,0,0) = 20
    Eigen::Matrix4d preview = handler.GetPreviewTransform();
    EXPECT_NEAR(preview(0, 3), 20.0, 1e-6);
}

TEST(DragInteractionHandlerTest, CancelDrag)
{
    TransformService transformService;
    SelectionService selectionService;
    CommandManager commandManager;

    DragInteractionHandler handler(&transformService, &selectionService, &commandManager);

    // Set initial transform
    Eigen::Matrix4d initial = Eigen::Matrix4d::Identity();
    initial(0, 3) = 100.0;
    transformService.SetTransform("entity-1", initial);

    Eigen::Vector3d start(0.0, 0.0, 0.0);
    Eigen::Vector3d current(10.0, 0.0, 0.0);

    handler.StartDrag("entity-1", start, current);
    handler.UpdateDrag(current);
    handler.CancelDrag();

    // Transform should be restored
    Eigen::Matrix4d transform = transformService.GetTransform("entity-1");
    EXPECT_NEAR(transform(0, 3), 100.0, 1e-6);
}

TEST(DragInteractionHandlerTest, EndDragCreatesCommand)
{
    TransformService transformService;
    SelectionService selectionService;
    CommandManager commandManager;

    DragInteractionHandler handler(&transformService, &selectionService, &commandManager);

    Eigen::Vector3d start(0.0, 0.0, 0.0);
    Eigen::Vector3d current(10.0, 0.0, 0.0);

    handler.StartDrag("entity-1", start, current);
    bool result = handler.EndDrag();

    EXPECT_TRUE(result);
    EXPECT_EQ(commandManager.GetCommandCount(), 1);
    EXPECT_TRUE(commandManager.CanUndo());
}

TEST(DragInteractionHandlerTest, AxisConstraint)
{
    TransformService transformService;
    SelectionService selectionService;
    CommandManager commandManager;

    DragInteractionHandler handler(&transformService, &selectionService, &commandManager);

    handler.SetAxisConstraint(AxisConstraint::X);
    EXPECT_EQ(handler.GetAxisConstraint(), AxisConstraint::X);

    handler.SetAxisConstraint(AxisConstraint::Y);
    EXPECT_EQ(handler.GetAxisConstraint(), AxisConstraint::Y);
}

TEST(DragInteractionHandlerTest, SnapSettings)
{
    TransformService transformService;
    SelectionService selectionService;
    CommandManager commandManager;

    DragInteractionHandler handler(&transformService, &selectionService, &commandManager);

    handler.SetSnapEnabled(true);
    EXPECT_TRUE(handler.IsSnapEnabled());

    handler.SetSnapStep(1.0);
    EXPECT_DOUBLE_EQ(handler.GetSnapStep(), 1.0);
}

TEST(DragInteractionHandlerTest, UndoAfterDrag)
{
    TransformService transformService;
    SelectionService selectionService;
    CommandManager commandManager;

    DragInteractionHandler handler(&transformService, &selectionService, &commandManager);

    Eigen::Vector3d start(0.0, 0.0, 0.0);
    Eigen::Vector3d current(10.0, 0.0, 0.0);

    handler.StartDrag("entity-1", start, current);
    handler.EndDrag();

    // Transform should be moved
    Eigen::Matrix4d transform = transformService.GetTransform("entity-1");
    EXPECT_NEAR(transform(0, 3), 10.0, 1e-6);

    // Undo should restore
    commandManager.Undo();
    transform = transformService.GetTransform("entity-1");
    EXPECT_NEAR(transform(0, 3), 0.0, 1e-6);
}
