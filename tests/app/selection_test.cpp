/**
 * @file selection_test.cpp
 * @brief Tests for SelectionService - entity selection management
 */

#include <gtest/gtest.h>
#include <string>
#include <memory>
#include <vector>

// Include the SelectionService header
#include <SelectionService.h>

// Test SelectionService construction
TEST(SelectionServiceTest, Construction)
{
    SelectionService service;
    EXPECT_TRUE(true);
}

// Test initial state - no selection
TEST(SelectionServiceTest, InitialState)
{
    SelectionService service;
    EXPECT_FALSE(service.HasSelection());
    EXPECT_EQ(service.GetPrimarySelection(), std::nullopt);
    EXPECT_EQ(service.GetSelectedCount(), 0);
}

// Test selecting a single entity
TEST(SelectionServiceTest, SelectSingleEntity)
{
    SelectionService service;

    service.Select("entity-1");

    EXPECT_TRUE(service.HasSelection());
    EXPECT_EQ(service.GetPrimarySelection(), "entity-1");
    EXPECT_EQ(service.GetSelectedCount(), 1);
}

// Test clearing selection
TEST(SelectionServiceTest, ClearSelection)
{
    SelectionService service;

    service.Select("entity-1");
    service.Select("entity-2");
    service.ClearSelection();

    EXPECT_FALSE(service.HasSelection());
    EXPECT_EQ(service.GetPrimarySelection(), std::nullopt);
    EXPECT_EQ(service.GetSelectedCount(), 0);
}

// Test selecting multiple entities
TEST(SelectionServiceTest, SelectMultipleEntities)
{
    SelectionService service;

    service.Select("entity-1");
    service.Select("entity-2");
    service.Select("entity-3");

    EXPECT_EQ(service.GetSelectedCount(), 3);
    EXPECT_EQ(service.GetPrimarySelection(), "entity-1");
}

// Test isSelected
TEST(SelectionServiceTest, IsSelected)
{
    SelectionService service;

    service.Select("entity-1");

    EXPECT_TRUE(service.IsSelected("entity-1"));
    EXPECT_FALSE(service.IsSelected("entity-2"));
}

// Test toggle selection
TEST(SelectionServiceTest, ToggleSelection)
{
    SelectionService service;

    service.Toggle("entity-1");
    EXPECT_TRUE(service.IsSelected("entity-1"));

    service.Toggle("entity-1");
    EXPECT_FALSE(service.IsSelected("entity-1"));
}

// Test get all selected
TEST(SelectionServiceTest, GetAllSelected)
{
    SelectionService service;

    service.Select("entity-1");
    service.Select("entity-2");
    service.Select("entity-3");

    auto selected = service.GetAllSelected();
    EXPECT_EQ(selected.size(), 3);
}

// Test deselect
TEST(SelectionServiceTest, Deselect)
{
    SelectionService service;

    service.Select("entity-1");
    service.Select("entity-2");
    service.Deselect("entity-1");

    EXPECT_EQ(service.GetSelectedCount(), 1);
    EXPECT_FALSE(service.IsSelected("entity-1"));
    EXPECT_TRUE(service.IsSelected("entity-2"));
}

// Test selection changed signal/callback
TEST(SelectionServiceTest, SelectionChangedCallback)
{
    SelectionService service;
    int callbackCount = 0;

    service.SetSelectionChangedCallback([&callbackCount]() {
        callbackCount++;
    });

    service.Select("entity-1");
    EXPECT_EQ(callbackCount, 1);

    service.Select("entity-2");
    EXPECT_EQ(callbackCount, 2);

    service.ClearSelection();
    EXPECT_EQ(callbackCount, 3);
}
