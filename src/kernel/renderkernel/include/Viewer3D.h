/**
 * @file Viewer3D.h
 * @brief 3D Viewer class for rendering CAD geometry and point clouds
 */

#ifndef VIEWER_3D_H
#define VIEWER_3D_H

#include <memory>
#include <vector>
#include <string>
#include <unordered_map>
#include <Eigen/Dense>

#include <vtkSmartPointer.h>
#include <vtkRenderer.h>
#include <vtkActor.h>
#include <vtkPolyDataMapper.h>
#include <vtkPoints.h>
#include <vtkCellArray.h>
#include <vtkPolyData.h>
#include <vtkGenericOpenGLRenderWindow.h>
#include <vtkAxesActor.h>

// Forward declarations
class CadEntity;
class PointCloudEntity;

/**
 * @class Viewer3D
 * @brief 3D viewer for rendering CAD geometry and point clouds using VTK
 *
 * This class provides functionality to:
 * - Convert CAD shapes (OCCT) to VTK meshes
 * - Display point clouds
 * - Manage the VTK rendering pipeline
 */
class Viewer3D
{
public:
    /**
     * @brief Default constructor
     */
    Viewer3D();

    /**
     * @brief Destructor
     */
    ~Viewer3D();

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
     * @brief Get the VTK renderer
     * @return Smart pointer to the renderer
     */
    vtkSmartPointer<vtkRenderer> GetRenderer() const;

    /**
     * @brief Get the VTK render window
     * @return Smart pointer to the render window
     */
    vtkSmartPointer<vtkGenericOpenGLRenderWindow> GetRenderWindow() const;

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
     * @brief Get the number of rendered actors
     * @return Number of actors
     */
    int GetActorCount() const;

    /**
     * @brief Update actor transform by actor pointer
     * @param actor Pointer to the actor
     * @param transform 4x4 transform matrix
     */
    void UpdateActorTransform(vtkActor* actor, const Eigen::Matrix4d& transform);

    /**
     * @brief Get actor by entity ID
     * @param entityId Entity ID string
     * @return Pointer to actor, nullptr if not found
     */
    vtkActor* GetActorById(const std::string& entityId) const;

    /**
     * @brief Show/hide axes
     * @param visible True to show axes
     */
    void SetAxesVisible(bool visible);

    /**
     * @brief Check if axes are visible
     * @return True if axes are visible
     */
    bool IsAxesVisible() const;

private:
    /**
     * @brief Convert OCCT shape to VTK polydata
     * @param entity The CAD entity
     * @return VTK polydata
     */
    vtkSmartPointer<vtkPolyData> ConvertShapeToPolyData(const CadEntity& entity);

    /**
     * @brief Convert point cloud to VTK polydata
     * @param entity The point cloud entity
     * @return VTK polydata
     */
    vtkSmartPointer<vtkPolyData> ConvertPointCloudToPolyData(const PointCloudEntity& entity);

    /**
     * @brief Create actor from polydata
     * @param polydata The polydata
     * @return Smart pointer to the actor
     */
    vtkSmartPointer<vtkActor> CreateActorFromPolyData(vtkSmartPointer<vtkPolyData> polydata);

    // VTK components
    vtkSmartPointer<vtkRenderer> renderer_;
    vtkSmartPointer<vtkGenericOpenGLRenderWindow> renderWindow_;
    std::vector<vtkSmartPointer<vtkActor>> actors_;
    std::unordered_map<std::string, vtkActor*> actorMap_;  ///< Map entity ID to actor
    vtkSmartPointer<vtkAxesActor> axesActor_;  ///< Axes actor for coordinate system
    bool wireframeMode_ = false;
    bool axesVisible_ = true;
};

#endif // VIEWER_3D_H
