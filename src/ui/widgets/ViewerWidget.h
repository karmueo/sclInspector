/**
 * @file ViewerWidget.h
 * @brief Qt/VTK viewer widget for 3D visualization
 */

#ifndef VIEWER_WIDGET_H
#define VIEWER_WIDGET_H

#include <QWidget>
#include <memory>

// VTK includes
#include <vtkSmartPointer.h>
#include <vtkRenderer.h>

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

private:
    /**
     * @brief Initialize the widget
     */
    void InitWidget();

    // 3D viewer
    std::unique_ptr<Viewer3D> viewer_;
};

#endif // VIEWER_WIDGET_H
