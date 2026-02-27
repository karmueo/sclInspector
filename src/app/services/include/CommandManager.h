/**
 * @file CommandManager.h
 * @brief Command manager for executing, undoing, and redoing commands
 */

#ifndef COMMAND_MANAGER_H
#define COMMAND_MANAGER_H

#include <ICommand.h>
#include <memory>
#include <vector>
#include <string>

/**
 * @class CommandManager
 * @brief Manages command execution, undo, and redo operations
 *
 * Implements the Command Manager pattern with support for:
 * - Executing commands and adding to undo stack
 * - Undoing last command
 * - Redoing previously undone command
 * - Clearing command history
 */
class CommandManager
{
public:
    /**
     * @brief Default constructor
     */
    CommandManager();

    /**
     * @brief Destructor
     */
    ~CommandManager();

    /**
     * @brief Execute a command
     * @param command Unique pointer to command to execute
     * @return true if execution successful, false otherwise
     *
     * If execution succeeds, the command is added to the undo stack.
     * The redo stack is cleared when a new command is executed.
     */
    bool Execute(std::unique_ptr<ICommand> command);

    /**
     * @brief Undo the last command
     * @return true if undo successful, false otherwise
     */
    bool Undo();

    /**
     * @brief Redo the last undone command
     * @return true if redo successful, false otherwise
     */
    bool Redo();

    /**
     * @brief Check if undo is available
     * @return true if there are commands to undo
     */
    bool CanUndo() const;

    /**
     * @brief Check if redo is available
     * @return true if there are commands to redo
     */
    bool CanRedo() const;

    /**
     * @brief Get the number of commands in history
     * @return Number of commands in undo stack
     */
    std::size_t GetCommandCount() const;

    /**
     * @brief Clear all command history
     */
    void Clear();

    /**
     * @brief Get names of all commands in history
     * @return Vector of command names
     */
    std::vector<std::string> GetCommandNames() const;

    /**
     * @brief Get the name of the next command to undo
     * @return Command name, empty if no command to undo
     */
    std::string GetUndoCommandName() const;

    /**
     * @brief Get the name of the next command to redo
     * @return Command name, empty if no command to redo
     */
    std::string GetRedoCommandName() const;

private:
    std::vector<std::unique_ptr<ICommand>> undoStack_;   ///< Stack of executed commands
    std::vector<std::unique_ptr<ICommand>> redoStack_;   ///< Stack of undone commands
};

#endif // COMMAND_MANAGER_H
