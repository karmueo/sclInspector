/**
 * @file DragInteractionHandler.cpp
 * @brief Implementation of DragInteractionHandler
 */

#include <DragInteractionHandler.h>
#include <TransformService.h>
#include <SelectionService.h>
#include <CommandManager.h>
#include <CmdMoveEntity.h>

DragInteractionHandler::DragInteractionHandler(
    TransformService* transformService,
    SelectionService* selectionService,
    CommandManager* commandManager)
    : transformService_(transformService)
    , selectionService_(selectionService)
    , commandManager_(commandManager)
    , dragging_(false)
    , currentConstraint_(AxisConstraint::ViewPlane)
{
}

DragInteractionHandler::~DragInteractionHandler() = default;

void DragInteractionHandler::StartDrag(
    const std::string& entityId,
    const Eigen::Vector3d& startPoint,
    const Eigen::Vector3d& currentPoint)
{
    if (!transformService_) {
        return;
    }

    draggedEntityId_ = entityId;
    startPoint_ = startPoint;
    lastPoint_ = currentPoint;

    // Store original transform for cancel
    originalTransform_ = transformService_->GetTransform(entityId);
    previewTransform_ = originalTransform_;

    dragging_ = true;
}

void DragInteractionHandler::UpdateDrag(const Eigen::Vector3d& currentPoint)
{
    if (!dragging_ || !transformService_) {
        return;
    }

    // Calculate delta from start point (not cumulative from last point)
    Eigen::Vector3d delta = currentPoint - startPoint_;

    // Apply axis constraint
    delta = constraintSolver_.Apply(delta, currentConstraint_);

    // Apply snap
    if (snapCalculator_.IsEnabled()) {
        Eigen::Vector3d snapped = snapCalculator_.Snap(delta);
        delta = snapped;
    }

    // Update preview transform - total delta from original position
    Eigen::Matrix4d deltaMatrix = Eigen::Matrix4d::Identity();
    deltaMatrix.block<3, 1>(0, 3) = delta;
    previewTransform_ = originalTransform_ * deltaMatrix;

    // Apply absolute transform (not delta) to transform service
    transformService_->SetTransform(draggedEntityId_, previewTransform_);

    // Update last point
    lastPoint_ = currentPoint;

    // Notify callback
    if (callback_) {
        callback_(draggedEntityId_, previewTransform_);
    }
}

bool DragInteractionHandler::EndDrag()
{
    if (!dragging_ || !commandManager_ || !transformService_) {
        CancelDrag();
        return false;
    }

    // Calculate final delta from start point
    Eigen::Vector3d delta3d = lastPoint_ - startPoint_;
    Eigen::Vector3d currentPos = Eigen::Vector3d(
        originalTransform_(0, 3),
        originalTransform_(1, 3),
        originalTransform_(2, 3)
    );

    // Apply snap to final delta
    if (snapCalculator_.IsEnabled()) {
        delta3d = snapCalculator_.SnapDelta(currentPos, delta3d);
    }

    // Apply axis constraint
    delta3d = constraintSolver_.Apply(delta3d, GetAxisConstraint());

    // Skip if no movement
    if (delta3d.norm() < 1e-10) {
        dragging_ = false;
        return true;
    }

    // Create and execute move command
    Eigen::Matrix4d deltaMatrix = Eigen::Matrix4d::Identity();
    deltaMatrix.block<3, 1>(0, 3) = delta3d;

    auto cmd = std::make_unique<CmdMoveEntity>(
        draggedEntityId_,
        deltaMatrix,
        transformService_,
        selectionService_
    );

    bool result = commandManager_->Execute(std::move(cmd));

    dragging_ = false;
    return result;
}

void DragInteractionHandler::CancelDrag()
{
    if (transformService_ && !draggedEntityId_.empty()) {
        // Restore original transform
        transformService_->SetTransform(draggedEntityId_, originalTransform_);
    }

    dragging_ = false;
    previewTransform_ = Eigen::Matrix4d::Identity();
}

bool DragInteractionHandler::IsDragging() const
{
    return dragging_;
}

void DragInteractionHandler::SetAxisConstraint(AxisConstraint constraint)
{
    currentConstraint_ = constraint;
}

AxisConstraint DragInteractionHandler::GetAxisConstraint() const
{
    return currentConstraint_;
}

void DragInteractionHandler::SetSnapEnabled(bool enabled)
{
    snapCalculator_.SetEnabled(enabled);
}

bool DragInteractionHandler::IsSnapEnabled() const
{
    return snapCalculator_.IsEnabled();
}

void DragInteractionHandler::SetSnapStep(double step)
{
    snapCalculator_.SetStep(step);
}

double DragInteractionHandler::GetSnapStep() const
{
    return snapCalculator_.GetStep();
}

void DragInteractionHandler::SetCamera(
    const Eigen::Vector3d& cameraPosition,
    const Eigen::Vector3d& cameraForward)
{
    constraintSolver_.SetCamera(cameraPosition, cameraForward);
}

void DragInteractionHandler::SetTransformChangedCallback(TransformChangedCallback callback)
{
    callback_ = std::move(callback);
}

Eigen::Matrix4d DragInteractionHandler::GetPreviewTransform() const
{
    return previewTransform_;
}

std::string DragInteractionHandler::GetDraggedEntityId() const
{
    return draggedEntityId_;
}

Eigen::Vector3d DragInteractionHandler::CalculateDelta(const Eigen::Vector3d& currentPoint)
{
    return currentPoint - lastPoint_;
}
