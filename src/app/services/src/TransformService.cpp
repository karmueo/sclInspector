/**
 * @file TransformService.cpp
 * @brief Implementation of TransformService
 */

#include <TransformService.h>

TransformService::TransformService() = default;

TransformService::~TransformService() = default;

TransformService::TransformMatrix TransformService::GetTransform(const EntityId& entityId) const
{
    auto it = transforms_.find(entityId);
    if (it != transforms_.end()) {
        return it->second;
    }
    return TransformMatrix::Identity();
}

void TransformService::SetTransform(const EntityId& entityId, const TransformMatrix& transform)
{
    // Only notify if transform actually changes
    auto it = transforms_.find(entityId);
    if (it == transforms_.end() || !it->second.isApprox(transform)) {
        transforms_[entityId] = transform;
        NotifyTransformChanged(entityId);
    }
}

bool TransformService::HasTransform(const EntityId& entityId) const
{
    // Check if entity exists in the map (regardless of whether transform is identity)
    return transforms_.find(entityId) != transforms_.end();
}

TransformService::TransformMatrix TransformService::ApplyDelta(
    const EntityId& entityId,
    const TransformMatrix& delta)
{
    auto current = GetTransform(entityId);
    auto result = current * delta;
    return result;
}

void TransformService::PreviewTransform(
    const EntityId& entityId,
    const TransformMatrix& previewTransform)
{
    // Preview does NOT modify the actual transform
    // It just stores the preview value temporarily (in a separate preview map if needed)
    // For now, we just calculate and discard - actual implementation might store preview separately
    // This is a placeholder - full implementation would store preview separately
    (void)entityId;
    (void)previewTransform;
}

void TransformService::CommitTransform(
    const EntityId& entityId,
    const TransformMatrix& transform)
{
    transforms_[entityId] = transform;
    NotifyTransformChanged(entityId);
}

void TransformService::ResetTransform(const EntityId& entityId)
{
    transforms_[entityId] = TransformMatrix::Identity();
    NotifyTransformChanged(entityId);
}

void TransformService::SetTransformChangedCallback(TransformChangedCallback callback)
{
    callback_ = std::move(callback);
}

std::vector<TransformService::EntityId> TransformService::GetTransformedEntities() const
{
    std::vector<EntityId> result;
    for (const auto& pair : transforms_) {
        if (!pair.second.isApprox(TransformMatrix::Identity())) {
            result.push_back(pair.first);
        }
    }
    return result;
}

void TransformService::NotifyTransformChanged(const EntityId& entityId)
{
    if (callback_) {
        callback_(entityId);
    }
}
