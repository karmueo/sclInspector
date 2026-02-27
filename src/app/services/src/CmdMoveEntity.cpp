/**
 * @file CmdMoveEntity.cpp
 * @brief Implementation of CmdMoveEntity
 */

#include <CmdMoveEntity.h>
#include <TransformService.h>
#include <SelectionService.h>

CmdMoveEntity::CmdMoveEntity(
    const std::string& entityId,
    const Eigen::Matrix4d& delta,
    TransformService* transformService,
    SelectionService* selectionService)
    : entityId_(entityId)
    , delta_(delta)
    , transformService_(transformService)
    , selectionService_(selectionService)
    , executed_(false)
{
}

CmdMoveEntity::~CmdMoveEntity() = default;

std::string CmdMoveEntity::GetName() const
{
    return "Move Entity";
}

bool CmdMoveEntity::Execute()
{
    if (!transformService_) {
        return false;
    }

    // Store old transform for undo
    oldTransform_ = transformService_->GetTransform(entityId_);

    // Calculate new transform
    newTransform_ = oldTransform_ * delta_;

    // Apply new transform
    transformService_->SetTransform(entityId_, newTransform_);

    // Select the entity
    if (selectionService_) {
        selectionService_->Select(entityId_);
    }

    executed_ = true;
    return true;
}

bool CmdMoveEntity::Undo()
{
    if (!executed_ || !transformService_) {
        return false;
    }

    // Restore old transform
    transformService_->SetTransform(entityId_, oldTransform_);

    return true;
}

bool CmdMoveEntity::Redo()
{
    if (!executed_ || !transformService_) {
        return false;
    }

    // Re-apply new transform
    transformService_->SetTransform(entityId_, newTransform_);

    return true;
}
