/**
 * @file CommandManager.cpp
 * @brief Implementation of CommandManager
 */

#include <CommandManager.h>
#include <algorithm>

CommandManager::CommandManager() = default;

CommandManager::~CommandManager() = default;

bool CommandManager::Execute(std::unique_ptr<ICommand> command)
{
    if (!command) {
        return false;
    }

    if (!command->Execute()) {
        return false;
    }

    // Add to undo stack
    undoStack_.push_back(std::move(command));

    // Clear redo stack when new command is executed
    redoStack_.clear();

    return true;
}

bool CommandManager::Undo()
{
    if (undoStack_.empty()) {
        return false;
    }

    // Get the last command
    auto& command = undoStack_.back();

    if (!command->Undo()) {
        return false;
    }

    // Move from undo stack to redo stack
    redoStack_.push_back(std::move(command));
    undoStack_.pop_back();

    return true;
}

bool CommandManager::Redo()
{
    if (redoStack_.empty()) {
        return false;
    }

    // Get the last undone command
    auto& command = redoStack_.back();

    if (!command->Redo()) {
        return false;
    }

    // Move from redo stack to undo stack
    undoStack_.push_back(std::move(command));
    redoStack_.pop_back();

    return true;
}

bool CommandManager::CanUndo() const
{
    return !undoStack_.empty();
}

bool CommandManager::CanRedo() const
{
    return !redoStack_.empty();
}

std::size_t CommandManager::GetCommandCount() const
{
    return undoStack_.size();
}

void CommandManager::Clear()
{
    undoStack_.clear();
    redoStack_.clear();
}

std::vector<std::string> CommandManager::GetCommandNames() const
{
    std::vector<std::string> names;
    names.reserve(undoStack_.size());

    for (const auto& cmd : undoStack_) {
        names.push_back(cmd->GetName());
    }

    return names;
}

std::string CommandManager::GetUndoCommandName() const
{
    if (undoStack_.empty()) {
        return "";
    }
    return undoStack_.back()->GetName();
}

std::string CommandManager::GetRedoCommandName() const
{
    if (redoStack_.empty()) {
        return "";
    }
    return redoStack_.back()->GetName();
}
