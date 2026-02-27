/**
 * @file TransformService.h
 * @brief Service for managing entity transformations
 */

#ifndef TRANSFORM_SERVICE_H
#define TRANSFORM_SERVICE_H

#include <string>
#include <unordered_map>
#include <functional>
#include <Eigen/Dense>

/**
 * @class TransformService
 * @brief Manages entity transformations
 *
 * Provides functionality for:
 * - Getting/setting entity transforms
 * - Preview transforms (without committing)
 * - Transform delta application
 * - Transform change notifications
 */
class TransformService
{
public:
    /**
     * @brief Type for entity ID
     */
    using EntityId = std::string;

    /**
     * @brief Type for transform matrix (4x4 homogeneous)
     */
    using TransformMatrix = Eigen::Matrix4d;

    /**
     * @brief Type for transform changed callback
     */
    using TransformChangedCallback = std::function<void(const EntityId& entityId)>;

    /**
     * @brief Default constructor
     */
    TransformService();

    /**
     * @brief Destructor
     */
    ~TransformService();

    /**
     * @brief Get transform for an entity
     * @param entityId ID of entity
     * @return Transform matrix (identity if not set)
     */
    TransformMatrix GetTransform(const EntityId& entityId) const;

    /**
     * @brief Set transform for an entity
     * @param entityId ID of entity
     * @param transform Transform matrix
     */
    void SetTransform(const EntityId& entityId, const TransformMatrix& transform);

    /**
     * @brief Check if entity has a transform
     * @param entityId ID of entity
     * @return true if entity has a non-identity transform
     */
    bool HasTransform(const EntityId& entityId) const;

    /**
     * @brief Apply delta transform to entity
     * @param entityId ID of entity
     * @param delta Delta transform to apply
     * @return New transform matrix
     */
    TransformMatrix ApplyDelta(const EntityId& entityId, const TransformMatrix& delta);

    /**
     * @brief Preview transform (without committing)
     * @param entityId ID of entity
     * @param previewTransform Preview transform
     */
    void PreviewTransform(const EntityId& entityId, const TransformMatrix& previewTransform);

    /**
     * @brief Commit transform (save changes)
     * @param entityId ID of entity
     * @param transform Transform to commit
     */
    void CommitTransform(const EntityId& entityId, const TransformMatrix& transform);

    /**
     * @brief Reset transform to identity
     * @param entityId ID of entity
     */
    void ResetTransform(const EntityId& entityId);

    /**
     * @brief Set callback for transform changes
     * @param callback Function to call when transform changes
     */
    void SetTransformChangedCallback(TransformChangedCallback callback);

    /**
     * @brief Get all entities with transforms
     * @return Vector of entity IDs
     */
    std::vector<EntityId> GetTransformedEntities() const;

private:
    /**
     * @brief Notify observers of transform change
     * @param entityId ID of entity that changed
     */
    void NotifyTransformChanged(const EntityId& entityId);

    std::unordered_map<EntityId, TransformMatrix> transforms_;  ///< Entity transforms
    TransformChangedCallback callback_;                            ///< Transform change callback
};

#endif // TRANSFORM_SERVICE_H
