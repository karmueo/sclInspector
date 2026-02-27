/**
 * @file SelectionService.cpp
 * @brief Implementation of SelectionService
 */

#include <SelectionService.h>
#include <algorithm>

SelectionService::SelectionService() = default;

SelectionService::~SelectionService() = default;

void SelectionService::Select(const EntityId& entityId)
{
    if (!IsSelected(entityId)) {
        selectedEntities_.push_back(entityId);
        NotifySelectionChanged();
    }
}

void SelectionService::Deselect(const EntityId& entityId)
{
    auto it = std::find(selectedEntities_.begin(), selectedEntities_.end(), entityId);
    if (it != selectedEntities_.end()) {
        selectedEntities_.erase(it);
        NotifySelectionChanged();
    }
}

void SelectionService::Toggle(const EntityId& entityId)
{
    if (IsSelected(entityId)) {
        Deselect(entityId);
    } else {
        Select(entityId);
    }
}

void SelectionService::ClearSelection()
{
    if (!selectedEntities_.empty()) {
        selectedEntities_.clear();
        NotifySelectionChanged();
    }
}

bool SelectionService::HasSelection() const
{
    return !selectedEntities_.empty();
}

bool SelectionService::IsSelected(const EntityId& entityId) const
{
    return std::find(selectedEntities_.begin(), selectedEntities_.end(), entityId)
           != selectedEntities_.end();
}

std::optional<SelectionService::EntityId> SelectionService::GetPrimarySelection() const
{
    if (selectedEntities_.empty()) {
        return std::nullopt;
    }
    return selectedEntities_.front();
}

std::size_t SelectionService::GetSelectedCount() const
{
    return selectedEntities_.size();
}

std::vector<SelectionService::EntityId> SelectionService::GetAllSelected() const
{
    return selectedEntities_;
}

void SelectionService::SetSelectionChangedCallback(SelectionChangedCallback callback)
{
    callback_ = std::move(callback);
}

void SelectionService::NotifySelectionChanged()
{
    if (callback_) {
        callback_();
    }
}
