/**
 * @file ViewerWidget.cpp
 * @brief Implementation of ViewerWidget class
 */

#include "ViewerWidget.h"
#include <Viewer3D.h>
#include <CadEntity.h>
#include <PointCloudEntity.h>

#include <QVBoxLayout>
#include <QVTKOpenGLStereoWidget.h>
#include <vtkRenderWindowInteractor.h>
#include <vtkInteractorStyleTrackballCamera.h>
#include <vtkCellArray.h>

ViewerWidget::ViewerWidget(QWidget* parent)
    : QWidget(parent)
{
    setMinimumSize(400, 300);

    InitWidget();
}

ViewerWidget::~ViewerWidget() = default;

void ViewerWidget::InitWidget()
{
    // Create layout
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);

    // Create QVTKOpenGLStereoWidget
    QVTKOpenGLStereoWidget* vtkWidget = new QVTKOpenGLStereoWidget(this);
    vtkWidget->setFocusPolicy(Qt::StrongFocus);
    layout->addWidget(vtkWidget);

    // Create viewer (this creates renderer and render window)
    viewer_ = std::make_unique<Viewer3D>();

    // Set the render window from viewer
    vtkWidget->setRenderWindow(viewer_->GetRenderWindow());

    // Get the interactor from the widget and set interaction style
    interactor_ = vtkWidget->interactor();
    if (interactor_) {
        vtkSmartPointer<vtkInteractorStyleTrackballCamera> style = vtkSmartPointer<vtkInteractorStyleTrackballCamera>::New();
        interactor_->SetInteractorStyle(style);
    }

    // Initialize pickers
    propPicker_ = vtkSmartPointer<vtkPropPicker>::New();
    worldPicker_ = vtkSmartPointer<vtkWorldPointPicker>::New();
}

bool ViewerWidget::RenderCadEntity(const CadEntity& entity)
{
    try {
        bool success = viewer_->RenderCadEntity(entity);
        if (success) {
            // Force render
            viewer_->GetRenderWindow()->Render();
            ResetCamera();
            emit RenderingComplete(viewer_->GetActorCount());
        } else {
            emit Error("Failed to render CAD entity");
        }
        return success;
    } catch (const std::exception& e) {
        emit Error(QString("Error rendering CAD: %1").arg(e.what()));
        return false;
    }
}

bool ViewerWidget::RenderPointCloud(const PointCloudEntity& entity)
{
    try {
        bool success = viewer_->RenderPointCloud(entity);
        if (success) {
            // Force render
            viewer_->GetRenderWindow()->Render();
            ResetCamera();
            emit RenderingComplete(viewer_->GetActorCount());
        } else {
            emit Error("Failed to render point cloud");
        }
        return success;
    } catch (const std::exception& e) {
        emit Error(QString("Error rendering point cloud: %1").arg(e.what()));
        return false;
    }
}

void ViewerWidget::Clear()
{
    viewer_->Clear();
    viewer_->GetRenderWindow()->Render();
}

void ViewerWidget::ResetCamera()
{
    viewer_->ResetCamera();
    viewer_->GetRenderWindow()->Render();
}

void ViewerWidget::SetBackground(double r, double g, double b)
{
    viewer_->SetBackground(r, g, b);
}

void ViewerWidget::SetWireframe(bool wireframe)
{
    viewer_->SetWireframe(wireframe);
    viewer_->GetRenderWindow()->Render();
}

vtkSmartPointer<vtkRenderer> ViewerWidget::GetRenderer() const
{
    return viewer_->GetRenderer();
}

void ViewerWidget::mousePressEvent(QMouseEvent* event)
{
    // Ensure widget has focus
    setFocus();
    emit MousePressed(event);
    QWidget::mousePressEvent(event);
}

void ViewerWidget::mouseMoveEvent(QMouseEvent* event)
{
    emit MouseMoved(event);
    QWidget::mouseMoveEvent(event);
}

void ViewerWidget::mouseReleaseEvent(QMouseEvent* event)
{
    emit MouseReleased(event);
    QWidget::mouseReleaseEvent(event);
}

vtkActor* ViewerWidget::PickActor(int x, int y)
{
    if (!viewer_ || !viewer_->GetRenderWindow()) {
        return nullptr;
    }

    vtkRenderWindow* window = viewer_->GetRenderWindow();
    if (!window) {
        return nullptr;
    }

    // Convert Qt coordinates to VTK coordinates
    // Qt: (0,0) is top-left, VTK: (0,0) is bottom-left
    int height = this->height();
    int vtkY = height - y;

    propPicker_->Pick(x, vtkY, 0, viewer_->GetRenderer());
    return propPicker_->GetActor();
}

bool ViewerWidget::GetWorldPosition(int x, int y, double worldPos[3])
{
    if (!viewer_ || !viewer_->GetRenderWindow()) {
        return false;
    }

    vtkRenderWindow* window = viewer_->GetRenderWindow();
    if (!window) {
        return false;
    }

    // Convert Qt coordinates to VTK coordinates
    int height = this->height();
    int vtkY = height - y;

    worldPicker_->Pick(x, vtkY, 0, viewer_->GetRenderer());
    worldPicker_->GetPickPosition(worldPos);

    return true;
}

void ViewerWidget::SetInteractorEnabled(bool enabled)
{
    if (interactor_) {
        if (enabled) {
            interactor_->Enable();
        } else {
            interactor_->Disable();
        }
    }
}

void ViewerWidget::UpdateActorTransform(const std::string& entityId, const Eigen::Matrix4d& transform)
{
    if (!viewer_) {
        return;
    }

    vtkActor* actor = viewer_->GetActorById(entityId);
    if (actor) {
        viewer_->UpdateActorTransform(actor, transform);
    }
}

void ViewerWidget::SetAxesVisible(bool visible)
{
    if (viewer_) {
        viewer_->SetAxesVisible(visible);
    }
}
