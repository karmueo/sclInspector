/**
 * @file command_test.cpp
 * @brief Tests for Command System - CommandManager, ICommand
 */

#include <gtest/gtest.h>
#include <string>
#include <memory>
#include <vector>
#include <sstream>

// Include the Command headers
#include <ICommand.h>
#include <CommandManager.h>

// Mock command for testing
class MockCommand : public ICommand
{
public:
    explicit MockCommand(const std::string& name, bool shouldFail = false)
        : name_(name), shouldFail_(shouldFail), executed_(false), undone_(false), redone_(false)
    {
    }

    std::string GetName() const override { return name_; }

    bool Execute() override
    {
        if (shouldFail_) {
            return false;
        }
        executed_ = true;
        return true;
    }

    bool Undo() override
    {
        if (!executed_) {
            return false;
        }
        undone_ = true;
        return true;
    }

    bool Redo() override
    {
        if (!undone_) {
            return false;
        }
        redone_ = true;
        return true;
    }

    bool WasExecuted() const { return executed_; }
    bool WasUndone() const { return undone_; }
    bool WasRedone() const { return redone_; }

private:
    std::string name_;
    bool shouldFail_;
    bool executed_;
    bool undone_;
    bool redone_;
};

// Test CommandManager construction
TEST(CommandManagerTest, Construction)
{
    CommandManager manager;
    EXPECT_TRUE(true);
}

// Test CommandManager initial state
TEST(CommandManagerTest, InitialState)
{
    CommandManager manager;
    EXPECT_FALSE(manager.CanUndo());
    EXPECT_FALSE(manager.CanRedo());
    EXPECT_EQ(manager.GetCommandCount(), 0);
}

// Test executing a command
TEST(CommandManagerTest, ExecuteSingleCommand)
{
    CommandManager manager;
    auto cmd = std::make_unique<MockCommand>("TestCommand");

    bool result = manager.Execute(std::move(cmd));

    EXPECT_TRUE(result);
    EXPECT_TRUE(manager.CanUndo());
    EXPECT_FALSE(manager.CanRedo());
    EXPECT_EQ(manager.GetCommandCount(), 1);
}

// Test undo
TEST(CommandManagerTest, Undo)
{
    CommandManager manager;
    auto cmd = std::make_unique<MockCommand>("TestCommand");

    manager.Execute(std::move(cmd));
    bool undoResult = manager.Undo();

    EXPECT_TRUE(undoResult);
    EXPECT_FALSE(manager.CanUndo());
    EXPECT_TRUE(manager.CanRedo());
}

// Test redo
TEST(CommandManagerTest, Redo)
{
    CommandManager manager;
    auto cmd = std::make_unique<MockCommand>("TestCommand");

    manager.Execute(std::move(cmd));
    manager.Undo();
    bool redoResult = manager.Redo();

    EXPECT_TRUE(redoResult);
    EXPECT_TRUE(manager.CanUndo());
    EXPECT_FALSE(manager.CanRedo());
}

// Test multiple commands
TEST(CommandManagerTest, MultipleCommands)
{
    CommandManager manager;

    manager.Execute(std::make_unique<MockCommand>("Cmd1"));
    manager.Execute(std::make_unique<MockCommand>("Cmd2"));
    manager.Execute(std::make_unique<MockCommand>("Cmd3"));

    EXPECT_EQ(manager.GetCommandCount(), 3);
    EXPECT_TRUE(manager.CanUndo());
    EXPECT_FALSE(manager.CanRedo());

    // Undo all
    manager.Undo();
    manager.Undo();
    manager.Undo();

    EXPECT_FALSE(manager.CanUndo());
    EXPECT_TRUE(manager.CanRedo());
}

// Test failed command doesn't add to stack
TEST(CommandManagerTest, FailedCommandNotAdded)
{
    CommandManager manager;
    auto cmd = std::make_unique<MockCommand>("FailedCommand", true);

    bool result = manager.Execute(std::move(cmd));

    EXPECT_FALSE(result);
    EXPECT_FALSE(manager.CanUndo());
    EXPECT_EQ(manager.GetCommandCount(), 0);
}

// Test clear
TEST(CommandManagerTest, Clear)
{
    CommandManager manager;

    manager.Execute(std::make_unique<MockCommand>("Cmd1"));
    manager.Execute(std::make_unique<MockCommand>("Cmd2"));
    manager.Clear();

    EXPECT_EQ(manager.GetCommandCount(), 0);
    EXPECT_FALSE(manager.CanUndo());
    EXPECT_FALSE(manager.CanRedo());
}

// Test command name history
TEST(CommandManagerTest, GetCommandNames)
{
    CommandManager manager;

    manager.Execute(std::make_unique<MockCommand>("Cmd1"));
    manager.Execute(std::make_unique<MockCommand>("Cmd2"));

    auto names = manager.GetCommandNames();
    EXPECT_EQ(names.size(), 2);
    EXPECT_EQ(names[0], "Cmd1");
    EXPECT_EQ(names[1], "Cmd2");
}
