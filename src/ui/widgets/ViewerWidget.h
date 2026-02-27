/**
 * @file ViewerWidget.h
 * @brief Qt/VTK viewer widget for 3D visualization
 */

#ifndef VIEWER_WIDGET_H
#define VIEWER_WIDGET_H

#include <QWidget>
#include <QMouseEvent>
#include <memory>
#include <string>
#include <Eigen/Dense>

// VTK includes
#include <vtkSmartPointer.h>
#include <vtkRenderer.h>
#include <vtkRenderWindowInteractor.h>
#include <vtkPropPicker.h>
#include <vtkWorldPointPicker.h>

// Forward declarations
class Viewer3D;
class CadEntity;
class PointCloudEntity;

/**
 * @class ViewerWidget
 * @brief Qt widget that integrates VTK 3D viewer with Qt
 *
 * Provides mouse-based view controls:
 * - Left mouse: Rotate
 * - Right mouse: Pan
 * - Scroll wheel: Zoom
 */
class ViewerWidget : public QWidget
{
    Q_OBJECT

public:
    /**
     * @brief Constructor
     * @param parent Parent widget
     */
    explicit ViewerWidget(QWidget* parent = nullptr);

    /**
     * @brief Destructor
     */
    ~ViewerWidget() override;

    /**
     * @brief Render a CAD entity
     * @param entity The CAD entity to render
     * @return true if rendering successful
     */
    bool RenderCadEntity(const CadEntity& entity);

    /**
     * @brief Render a point cloud entity
     * @param entity The point cloud entity to render
     * @return true if rendering successful
     */
    bool RenderPointCloud(const PointCloudEntity& entity);

    /**
     * @brief Clear all rendered objects
     */
    void Clear();

    /**
     * @brief Reset camera to fit all objects
     */
    void ResetCamera();

    /**
     * @brief Set background color
     * @param r Red component (0-1)
     * @param g Green component (0-1)
     * @param b Blue component (0-1)
     */
    void SetBackground(double r, double g, double b);

    /**
     * @brief Enable/disable wireframe mode
     * @param wireframe True for wireframe, false for solid
     */
    void SetWireframe(bool wireframe);

    /**
     * @brief Get the VTK renderer
     * @return Smart pointer to the renderer
     */
    vtkSmartPointer<vtkRenderer> GetRenderer() const;

    /**
     * @brief Pick an actor at screen coordinates
     * @param x Screen X coordinate
     * @param y Screen Y coordinate
     * @return Pointer to picked actor, nullptr if none
     */
    vtkActor* PickActor(int x, int y);

    /**
     * @brief Get world position from screen coordinates
     * @param x Screen X coordinate
     * @param y Screen Y coordinate
     * @param worldPos Output world position
     * @return true if successful
     */
    bool GetWorldPosition(int x, int y, double worldPos[3]);

    /**
     * @brief Enable or disable the interactor
     * @param enabled True to enable camera controls
     */
    void SetInteractorEnabled(bool enabled);

    /**
     * @brief Update actor transform by entity ID
     * @param entityId Entity ID
     * @param transform Transform matrix
     */
    void UpdateActorTransform(const std::string& entityId, const Eigen::Matrix4d& transform);

    /**
     * @brief Show/hide axes
     * @param visible True to show axes
     */
    void SetAxesVisible(bool visible);

signals:
    /**
     * @brief Signal emitted when rendering is complete
     * @param actorCount Number of rendered actors
     */
    void RenderingComplete(int actorCount);

    /**
     * @brief Signal emitted on error
     * @param errorMessage Error message
     */
    void Error(const QString& errorMessage);

    /**
     * @brief Signal emitted when mouse is pressed
     * @param event Mouse event
     */
    void MousePressed(QMouseEvent* event);

    /**
     * @brief Signal emitted when mouse is moved
     * @param event Mouse event
     */
    void MouseMoved(QMouseEvent* event);

    /**
     * @brief Signal emitted when mouse is released
     * @param event Mouse event
     */
    void MouseReleased(QMouseEvent* event);

protected:
    /**
     * @brief Mouse press event handler
     * @param event Mouse event
     */
    void mousePressEvent(QMouseEvent* event) override;

    /**
     * @brief Mouse move event handler
     * @param event Mouse event
     */
    void mouseMoveEvent(QMouseEvent* event) override;

    /**
     * @brief Mouse release event handler
     * @param event Mouse event
     */
    void mouseReleaseEvent(QMouseEvent* event) override;

private:
    /**
     * @brief Initialize the widget
     */
    void InitWidget();

    // 3D viewer
    std::unique_ptr<Viewer3D> viewer_;

    // VTK interactor
    vtkRenderWindowInteractor* interactor_ = nullptr;

    // Pickers
    vtkSmartPointer<vtkPropPicker> propPicker_;
    vtkSmartPointer<vtkWorldPointPicker> worldPicker_;
};

#endif // VIEWER_WIDGET_H
