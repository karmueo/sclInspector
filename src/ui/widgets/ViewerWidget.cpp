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
    layout->addWidget(vtkWidget);

    // Create viewer (this creates renderer and render window)
    viewer_ = std::make_unique<Viewer3D>();

    // Set the render window from viewer
    vtkWidget->setRenderWindow(viewer_->GetRenderWindow());

    // Get the interactor from the widget and set interaction style
    vtkRenderWindowInteractor* interactor = vtkWidget->interactor();
    if (interactor) {
        vtkSmartPointer<vtkInteractorStyleTrackballCamera> style = vtkSmartPointer<vtkInteractorStyleTrackballCamera>::New();
        interactor->SetInteractorStyle(style);
    }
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
