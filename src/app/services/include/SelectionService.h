/**
 * @file SelectionService.h
 * @brief Service for managing entity selection
 */

#ifndef SELECTION_SERVICE_H
#define SELECTION_SERVICE_H

#include <string>
#include <vector>
#include <functional>
#include <optional>

/**
 * @class SelectionService
 * @brief Manages entity selection state
 *
 * Provides functionality for:
 * - Single and multi-selection
 * - Primary selection (first selected)
 * - Selection change notifications
 */
class SelectionService
{
public:
    /**
     * @brief Type for entity ID
     */
    using EntityId = std::string;

    /**
     * @brief Type for selection changed callback
     */
    using SelectionChangedCallback = std::function<void()>;

    /**
     * @brief Default constructor
     */
    SelectionService();

    /**
     * @brief Destructor
     */
    ~SelectionService();

    /**
     * @brief Select an entity (adds to selection)
     * @param entityId ID of entity to select
     */
    void Select(const EntityId& entityId);

    /**
     * @brief Deselect an entity
     * @param entityId ID of entity to deselect
     */
    void Deselect(const EntityId& entityId);

    /**
     * @brief Toggle entity selection
     * @param entityId ID of entity to toggle
     */
    void Toggle(const EntityId& entityId);

    /**
     * @brief Clear all selections
     */
    void ClearSelection();

    /**
     * @brief Check if any entity is selected
     * @return true if there is at least one selection
     */
    bool HasSelection() const;

    /**
     * @brief Check if specific entity is selected
     * @param entityId ID of entity to check
     * @return true if entity is selected
     */
    bool IsSelected(const EntityId& entityId) const;

    /**
     * @brief Get the primary (first) selection
     * @return Optional containing entity ID if selected
     */
    std::optional<EntityId> GetPrimarySelection() const;

    /**
     * @brief Get count of selected entities
     * @return Number of selected entities
     */
    std::size_t GetSelectedCount() const;

    /**
     * @brief Get all selected entity IDs
     * @return Vector of entity IDs
     */
    std::vector<EntityId> GetAllSelected() const;

    /**
     * @brief Set callback for selection changes
     * @param callback Function to call when selection changes
     */
    void SetSelectionChangedCallback(SelectionChangedCallback callback);

private:
    /**
     * @brief Notify observers of selection change
     */
    void NotifySelectionChanged();

    std::vector<EntityId> selectedEntities_;  ///< List of selected entity IDs
    SelectionChangedCallback callback_;        ///< Selection change callback
};

#endif // SELECTION_SERVICE_H
