/**
 * @file interaction_test.cpp
 * @brief Tests for InteractionStateMachine - mode management
 */

#include <gtest/gtest.h>
#include <string>

// Include the InteractionStateMachine header
#include <InteractionStateMachine.h>

// Test InteractionStateMachine construction
TEST(InteractionStateMachineTest, Construction)
{
    InteractionStateMachine machine;
    EXPECT_TRUE(true);
}

// Test initial mode is Navigate
TEST(InteractionStateMachineTest, InitialMode)
{
    InteractionStateMachine machine;
    EXPECT_EQ(machine.GetCurrentMode(), InteractionMode::Navigate);
}

// Test switching to Select mode
TEST(InteractionStateMachineTest, SwitchToSelect)
{
    InteractionStateMachine machine;

    bool result = machine.SetMode(InteractionMode::Select);

    EXPECT_TRUE(result);
    EXPECT_EQ(machine.GetCurrentMode(), InteractionMode::Select);
}

// Test switching to Move mode
TEST(InteractionStateMachineTest, SwitchToMove)
{
    InteractionStateMachine machine;

    bool result = machine.SetMode(InteractionMode::Move);

    EXPECT_TRUE(result);
    EXPECT_EQ(machine.GetCurrentMode(), InteractionMode::Move);
}

// Test mode transition callback
TEST(InteractionStateMachineTest, ModeChangedCallback)
{
    InteractionStateMachine machine;
    int callbackCount = 0;
    InteractionMode capturedMode = InteractionMode::Navigate;

    machine.SetModeChangedCallback([&callbackCount, &capturedMode](InteractionMode mode) {
        callbackCount++;
        capturedMode = mode;
    });

    machine.SetMode(InteractionMode::Select);
    EXPECT_EQ(callbackCount, 1);
    EXPECT_EQ(capturedMode, InteractionMode::Select);

    machine.SetMode(InteractionMode::Move);
    EXPECT_EQ(callbackCount, 2);
    EXPECT_EQ(capturedMode, InteractionMode::Move);
}

// Test switching to same mode doesn't trigger callback
TEST(InteractionStateMachineTest, SameModeNoCallback)
{
    InteractionStateMachine machine;
    int callbackCount = 0;

    machine.SetModeChangedCallback([&callbackCount](InteractionMode) {
        callbackCount++;
    });

    machine.SetMode(InteractionMode::Navigate);  // Already in this mode
    EXPECT_EQ(callbackCount, 0);
}

// Test can check if in specific mode
TEST(InteractionStateMachineTest, IsInMode)
{
    InteractionStateMachine machine;

    EXPECT_TRUE(machine.IsInMode(InteractionMode::Navigate));

    machine.SetMode(InteractionMode::Select);
    EXPECT_TRUE(machine.IsInMode(InteractionMode::Select));
    EXPECT_FALSE(machine.IsInMode(InteractionMode::Navigate));
}

// Test axis constraint
TEST(InteractionStateMachineTest, AxisConstraint)
{
    InteractionStateMachine machine;

    // Default is ViewPlane
    EXPECT_EQ(machine.GetAxisConstraint(), AxisConstraint::ViewPlane);

    machine.SetAxisConstraint(AxisConstraint::X);
    EXPECT_EQ(machine.GetAxisConstraint(), AxisConstraint::X);

    machine.SetAxisConstraint(AxisConstraint::Free);
    EXPECT_EQ(machine.GetAxisConstraint(), AxisConstraint::Free);
}

// Test snap settings
TEST(InteractionStateMachineTest, SnapSettings)
{
    InteractionStateMachine machine;

    // Default snap is disabled
    EXPECT_FALSE(machine.IsSnapEnabled());
    EXPECT_DOUBLE_EQ(machine.GetSnapStep(), 0.5);

    machine.SetSnapEnabled(true);
    EXPECT_TRUE(machine.IsSnapEnabled());

    machine.SetSnapStep(1.0);
    EXPECT_DOUBLE_EQ(machine.GetSnapStep(), 1.0);
}

// Test move options
TEST(InteractionStateMachineTest, MoveOptions)
{
    InteractionStateMachine machine;

    MoveOptions options;
    options.constraint = AxisConstraint::Y;
    options.snapEnabled = true;
    options.snapStepMm = 2.0;

    machine.SetMoveOptions(options);

    MoveOptions retrieved = machine.GetMoveOptions();
    EXPECT_EQ(retrieved.constraint, AxisConstraint::Y);
    EXPECT_TRUE(retrieved.snapEnabled);
    EXPECT_DOUBLE_EQ(retrieved.snapStepMm, 2.0);
}
