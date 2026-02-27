/**
 * @file CmdMoveEntity.h
 * @brief Command for moving entities
 */

#ifndef CMD_MOVE_ENTITY_H
#define CMD_MOVE_ENTITY_H

#include <ICommand.h>
#include <Eigen/Dense>
#include <string>

// Forward declarations
class TransformService;
class SelectionService;

/**
 * @class CmdMoveEntity
 * @brief Command for moving an entity by a delta transform
 *
 * This command:
 * - Stores the old transform before moving
 * - Applies the delta transform
 * - Supports undo/redo by restoring old transform
 */
class CmdMoveEntity : public ICommand
{
public:
    /**
     * @brief Constructor
     * @param entityId ID of entity to move
     * @param delta Delta transform to apply
     * @param transformService Pointer to transform service
     * @param selectionService Pointer to selection service (optional, can be null)
     */
    CmdMoveEntity(
        const std::string& entityId,
        const Eigen::Matrix4d& delta,
        TransformService* transformService,
        SelectionService* selectionService = nullptr);

    /**
     * @brief Destructor
     */
    ~CmdMoveEntity() override;

    /**
     * @brief Get command name
     * @return Command name
     */
    std::string GetName() const override;

    /**
     * @brief Execute the move command
     * @return true if successful
     */
    bool Execute() override;

    /**
     * @brief Undo the move command
     * @return true if successful
     */
    bool Undo() override;

    /**
     * @brief Redo the move command
     * @return true if successful
     */
    bool Redo() override;

private:
    std::string entityId_;                    ///< Entity ID
    Eigen::Matrix4d delta_;                  ///< Delta transform
    Eigen::Matrix4d oldTransform_;           ///< Original transform (for undo)
    Eigen::Matrix4d newTransform_;           ///< New transform (for redo)
    TransformService* transformService_;      ///< Transform service
    SelectionService* selectionService_;      ///< Selection service
    bool executed_;                           ///< Flag indicating if command was executed
};

#endif // CMD_MOVE_ENTITY_H
