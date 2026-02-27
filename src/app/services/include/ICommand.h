/**
 * @file ICommand.h
 * @brief Command interface for undo/redo pattern
 */

#ifndef ICOMMAND_H
#define ICOMMAND_H

#include <string>

/**
 * @class ICommand
 * @brief Abstract base class for all commands in the application
 *
 * Commands follow the Command Pattern and support undo/redo operations.
 * Each command encapsulates an action and its inverse for undo capability.
 */
class ICommand
{
public:
    /**
     * @brief Virtual destructor
     */
    virtual ~ICommand() = default;

    /**
     * @brief Get the name of the command
     * @return Command name string
     */
    virtual std::string GetName() const = 0;

    /**
     * @brief Execute the command
     * @return true if execution successful, false otherwise
     */
    virtual bool Execute() = 0;

    /**
     * @brief Undo the command
     * @return true if undo successful, false otherwise
     */
    virtual bool Undo() = 0;

    /**
     * @brief Redo the command (re-execute after undo)
     * @return true if redo successful, false otherwise
     */
    virtual bool Redo() = 0;
};

#endif // ICOMMAND_H
