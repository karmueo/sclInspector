/**
 * @file DragInteractionHandler.h
 * @brief Handler for drag-based entity movement
 */

#ifndef DRAG_INTERACTION_HANDLER_H
#define DRAG_INTERACTION_HANDLER_H

#include <memory>
#include <functional>
#include <Eigen/Dense>

#include <AxisConstraintSolver.h>
#include <SnapCalculator.h>
#include <InteractionStateMachine.h>

// Forward declarations
class TransformService;
class SelectionService;
class CommandManager;

/**
 * @class DragInteractionHandler
 * @brief Handles drag-based entity movement
 *
 * Integrates:
 * - Axis constraints (X/Y/Z/ViewPlane/Free)
 * - Snap-to-grid functionality
 * - Transform service integration
 * - Command-based undo/redo
 */
class DragInteractionHandler
{
public:
    /**
     * @brief Callback for transform changes
     */
    using TransformChangedCallback = std::function<void(const std::string& entityId, const Eigen::Matrix4d& transform)>;

    /**
     * @brief Constructor
     * @param transformService Pointer to transform service
     * @param selectionService Pointer to selection service
     * @param commandManager Pointer to command manager
     */
    DragInteractionHandler(
        TransformService* transformService,
        SelectionService* selectionService,
        CommandManager* commandManager);

    /**
     * @brief Destructor
     */
    ~DragInteractionHandler();

    /**
     * @brief Start a drag operation
     * @param entityId ID of entity to move
     * @param startPoint 3D starting point in world coordinates
     * @param currentPoint 3D current point in world coordinates
     */
    void StartDrag(
        const std::string& entityId,
        const Eigen::Vector3d& startPoint,
        const Eigen::Vector3d& currentPoint);

    /**
     * @brief Update drag operation
     * @param currentPoint 3D current point in world coordinates
     */
    void UpdateDrag(const Eigen::Vector3d& currentPoint);

    /**
     * @brief End drag operation and commit
     * @return true if commit successful
     */
    bool EndDrag();

    /**
     * @brief Cancel drag operation
     */
    void CancelDrag();

    /**
     * @brief Check if currently dragging
     * @return true if dragging
     */
    bool IsDragging() const;

    /**
     * @brief Set axis constraint
     * @param constraint Axis constraint
     */
    void SetAxisConstraint(AxisConstraint constraint);

    /**
     * @brief Get axis constraint
     * @return Current axis constraint
     */
    AxisConstraint GetAxisConstraint() const;

    /**
     * @brief Set snap enabled
     * @param enabled True to enable snap
     */
    void SetSnapEnabled(bool enabled);

    /**
     * @brief Check if snap is enabled
     * @return True if enabled
     */
    bool IsSnapEnabled() const;

    /**
     * @brief Set snap step
     * @param step Snap step in mm
     */
    void SetSnapStep(double step);

    /**
     * @brief Get snap step
     * @return Snap step
     */
    double GetSnapStep() const;

    /**
     * @brief Set camera for view-plane constraint
     * @param cameraPosition Camera position
     * @param cameraForward Camera forward direction
     */
    void SetCamera(
        const Eigen::Vector3d& cameraPosition,
        const Eigen::Vector3d& cameraForward);

    /**
     * @brief Set callback for transform changes
     * @param callback Callback function
     */
    void SetTransformChangedCallback(TransformChangedCallback callback);

    /**
     * @brief Get current preview transform
     * @return Current preview transform
     */
    Eigen::Matrix4d GetPreviewTransform() const;

    /**
     * @brief Get dragged entity ID
     * @return Entity ID, empty if not dragging
     */
    std::string GetDraggedEntityId() const;

private:
    /**
     * @brief Calculate drag delta
     * @param currentPoint Current 3D point
     * @return Delta vector
     */
    Eigen::Vector3d CalculateDelta(const Eigen::Vector3d& currentPoint);

    TransformService* transformService_;        ///< Transform service
    SelectionService* selectionService_;        ///< Selection service
    CommandManager* commandManager_;            ///< Command manager

    AxisConstraintSolver constraintSolver_;     ///< Axis constraint solver
    SnapCalculator snapCalculator_;             ///< Snap calculator
    AxisConstraint currentConstraint_;          ///< Current axis constraint

    bool dragging_;                             ///< Dragging flag
    std::string draggedEntityId_;               ///< Currently dragged entity ID
    Eigen::Vector3d startPoint_;                ///< Drag start point
    Eigen::Vector3d lastPoint_;                 ///< Last drag point
    Eigen::Matrix4d originalTransform_;        ///< Original transform (for cancel)
    Eigen::Matrix4d previewTransform_;         ///< Current preview transform

    TransformChangedCallback callback_;         ///< Transform change callback
};

#endif // DRAG_INTERACTION_HANDLER_H
