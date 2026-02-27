/**
 * @file MainWindow.cpp
 * @brief Implementation of MainWindow class
 */

#include "MainWindow.h"
#include "ViewerWidget.h"
#include <ImportService.h>
#include <CadEntity.h>
#include <PointCloudEntity.h>
#include <CommandManager.h>
#include <SelectionService.h>
#include <TransformService.h>
#include <InteractionStateMachine.h>
#include <DragInteractionHandler.h>
#include <Eigen/Dense>

#include <QApplication>
#include <QCloseEvent>
#include <QLabel>
#include <QVariant>
#include <QToolBar>
#include <QComboBox>
#include <QDoubleSpinBox>
#include <QCheckBox>
#include <QDebug>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
    , importService_(std::make_unique<ImportService>())
    , commandManager_(std::make_unique<CommandManager>())
    , selectionService_(std::make_unique<SelectionService>())
    , transformService_(std::make_unique<TransformService>())
    , interactionStateMachine_(std::make_unique<InteractionStateMachine>())
{
    setWindowTitle("sclInspector - Industrial 3D Metrology");
    setMinimumSize(800, 600);

    // Initialize drag handler
    dragHandler_ = std::make_unique<DragInteractionHandler>(
        transformService_.get(),
        selectionService_.get(),
        commandManager_.get()
    );

    // Set callback for transform changes to update VTK actor
    dragHandler_->SetTransformChangedCallback([this](const std::string& entityId, const Eigen::Matrix4d& transform) {
        viewerWidget_->UpdateActorTransform(entityId, transform);
    });

    InitUI();
}

MainWindow::~MainWindow() = default;

void MainWindow::InitUI()
{
    CreateMenuBar();
    CreateStatusBar();

    // Create the viewer widget
    viewerWidget_ = new ViewerWidget(this);
    setCentralWidget(viewerWidget_);

    // Connect signals
    connect(viewerWidget_, &ViewerWidget::RenderingComplete,
           this, &MainWindow::OnRenderingComplete);
    connect(viewerWidget_, &ViewerWidget::Error,
           this, &MainWindow::OnViewerError);

    // Connect mouse events for drag interaction
    connect(viewerWidget_, &ViewerWidget::MousePressed,
            this, &MainWindow::OnMousePressed);
    connect(viewerWidget_, &ViewerWidget::MouseMoved,
            this, &MainWindow::OnMouseMoved);
    connect(viewerWidget_, &ViewerWidget::MouseReleased,
            this, &MainWindow::OnMouseReleased);
}

void MainWindow::CreateMenuBar()
{
    // File menu
    QMenu* fileMenu = menuBar()->addMenu(tr("&File"));

    // Open CAD action
    openCadAction_ = new QAction(tr("Open &CAD..."), this);
    openCadAction_->setShortcut(QKeySequence::Open);
    openCadAction_->setStatusTip(tr("Open a CAD file (STEP, IGES, STL)"));
    connect(openCadAction_, &QAction::triggered, this, &MainWindow::onOpenCadFile);
    fileMenu->addAction(openCadAction_);

    // Open Point Cloud action
    openPointCloudAction_ = new QAction(tr("Open &Point Cloud..."), this);
    openPointCloudAction_->setShortcut(QKeySequence(tr("Ctrl+Shift+O")));
    openPointCloudAction_->setStatusTip(tr("Open a point cloud file (STL, TXT, PLY, PCD)"));
    connect(openPointCloudAction_, &QAction::triggered, this, &MainWindow::onOpenPointCloudFile);
    fileMenu->addAction(openPointCloudAction_);

    fileMenu->addSeparator();

    // Clear action
    clearAction_ = new QAction(tr("&Clear"), this);
    clearAction_->setShortcut(QKeySequence(tr("Ctrl+Shift+C")));
    clearAction_->setStatusTip(tr("Clear all objects from the viewer"));
    connect(clearAction_, &QAction::triggered, this, &MainWindow::onClear);
    fileMenu->addAction(clearAction_);

    fileMenu->addSeparator();

    // Exit action
    exitAction_ = new QAction(tr("E&xit"), this);
    exitAction_->setShortcut(QKeySequence::Quit);
    exitAction_->setStatusTip(tr("Exit the application"));
    connect(exitAction_, &QAction::triggered, this, &MainWindow::onExit);
    fileMenu->addAction(exitAction_);

    // View menu
    QMenu* viewMenu = menuBar()->addMenu(tr("&View"));

    // Reset camera action
    resetCameraAction_ = new QAction(tr("&Reset Camera"), this);
    resetCameraAction_->setShortcut(QKeySequence(tr("Ctrl+R")));
    resetCameraAction_->setStatusTip(tr("Reset camera to fit all objects"));
    connect(resetCameraAction_, &QAction::triggered, this, &MainWindow::onResetCamera);
    viewMenu->addAction(resetCameraAction_);

    // Wireframe toggle
    wireframeAction_ = new QAction(tr("&Wireframe"), this);
    wireframeAction_->setCheckable(true);
    wireframeAction_->setStatusTip(tr("Toggle wireframe mode"));
    connect(wireframeAction_, &QAction::toggled, this, &MainWindow::onWireframeToggled);
    viewMenu->addAction(wireframeAction_);

    // Axes toggle
    QAction* axesAction = new QAction(tr("&Axes"), this);
    axesAction->setCheckable(true);
    axesAction->setChecked(true);
    axesAction->setShortcut(QKeySequence(tr("Ctrl+A")));
    axesAction->setStatusTip(tr("Toggle axes display (Ctrl+A)"));
    connect(axesAction, &QAction::toggled, this, [this](bool checked) {
        viewerWidget_->SetAxesVisible(checked);
        statusBar_->showMessage(checked ? tr("Axes: ON") : tr("Axes: OFF"));
    });
    viewMenu->addAction(axesAction);

    // Edit menu (for undo/redo)
    QMenu* editMenu = menuBar()->addMenu(tr("&Edit"));

    // Undo action
    undoAction_ = new QAction(tr("&Undo"), this);
    undoAction_->setShortcut(QKeySequence::Undo);
    undoAction_->setStatusTip(tr("Undo last operation"));
    undoAction_->setEnabled(false);
    connect(undoAction_, &QAction::triggered, this, &MainWindow::onUndo);
    editMenu->addAction(undoAction_);

    // Redo action
    redoAction_ = new QAction(tr("&Redo"), this);
    redoAction_->setShortcut(QKeySequence::Redo);
    redoAction_->setStatusTip(tr("Redo last undone operation"));
    redoAction_->setEnabled(false);
    connect(redoAction_, &QAction::triggered, this, &MainWindow::onRedo);
    editMenu->addAction(redoAction_);

    // Interaction menu
    QMenu* interactionMenu = menuBar()->addMenu(tr("&Interaction"));

    // Move mode action
    moveModeAction_ = new QAction(tr("&Move Mode"), this);
    moveModeAction_->setShortcut(QKeySequence(tr("M")));
    moveModeAction_->setCheckable(true);
    moveModeAction_->setStatusTip(tr("Toggle move mode (M)"));
    connect(moveModeAction_, &QAction::toggled, this, &MainWindow::onToggleMoveMode);
    interactionMenu->addAction(moveModeAction_);

    // Help menu
    QMenu* helpMenu = menuBar()->addMenu(tr("&Help"));

    // About action
    aboutAction_ = new QAction(tr("&About"), this);
    aboutAction_->setStatusTip(tr("Show application information"));
    connect(aboutAction_, &QAction::triggered, this, &MainWindow::onAbout);
    helpMenu->addAction(aboutAction_);

    // Create toolbar
    CreateToolbar();
}

void MainWindow::CreateStatusBar()
{
    statusBar_ = new QStatusBar(this);
    setStatusBar(statusBar_);
    statusBar_->showMessage(tr("Ready"));
}

void MainWindow::onOpenCadFile()
{
    QString filePath = QFileDialog::getOpenFileName(
        this,
        tr("Open CAD File"),
        QString(),
        tr("CAD Files (*.step *.stp *.STEP *.STP *.iges *.igs *.IGES *.IGS *.stl *.STL);;All Files (*)")
    );

    if (!filePath.isEmpty()) {
        ImportCadFile(filePath);
    }
}

void MainWindow::onOpenPointCloudFile()
{
    QString filePath = QFileDialog::getOpenFileName(
        this,
        tr("Open Point Cloud File"),
        QString(),
        tr("Point Cloud Files (*.stl *.STL *.txt *.TXT *.ply *.PLY *.pcd *.PCD);;All Files (*)")
    );

    if (!filePath.isEmpty()) {
        ImportPointCloudFile(filePath);
    }
}

void MainWindow::onClear()
{
    viewerWidget_->Clear();
    statusBar_->showMessage(tr("Viewer cleared"));
}

void MainWindow::onResetCamera()
{
    viewerWidget_->ResetCamera();
    statusBar_->showMessage(tr("Camera reset"));
}

void MainWindow::onWireframeToggled(bool checked)
{
    viewerWidget_->SetWireframe(checked);
    statusBar_->showMessage(checked ? tr("Wireframe mode enabled") : tr("Solid mode enabled"));
}

void MainWindow::onExit()
{
    close();
}

void MainWindow::onAbout()
{
    QMessageBox::about(this, tr("About sclInspector"),
        tr("sclInspector v1.0\n\n"
           "Industrial 3D Metrology Software\n\n"
           "Supported CAD formats: STEP, IGES, STL\n"
           "Supported Point Cloud formats: STL, TXT, PLY, PCD\n\n"
           "Controls:\n"
           "- Left mouse: Rotate\n"
           "- Right mouse: Pan\n"
           "- Scroll wheel: Zoom"));
}

void MainWindow::ImportCadFile(const QString& filePath)
{
    try {
        statusBar_->showMessage(tr("Loading CAD file: %1").arg(filePath));
        QApplication::processEvents();

        auto result = importService_->Import(filePath.toStdString());

        // Try to get CadEntity
        try {
            CadEntity entity = std::get<0>(result);
            viewerWidget_->RenderCadEntity(entity);
            ShowSuccess(tr("Loaded CAD: %1").arg(QString::fromStdString(entity.GetName())));
        } catch (const std::bad_variant_access&) {
            ShowError(tr("Unexpected error: result is not a CAD entity"));
        }
    } catch (const std::exception& e) {
        ShowError(tr("Failed to load CAD file:\n%1").arg(QString::fromStdString(e.what())));
    }
}

void MainWindow::ImportPointCloudFile(const QString& filePath)
{
    try {
        statusBar_->showMessage(tr("Loading point cloud file: %1").arg(filePath));
        QApplication::processEvents();

        auto result = importService_->Import(filePath.toStdString());

        // Try to get PointCloudEntity
        try {
            PointCloudEntity entity = std::get<1>(result);
            viewerWidget_->RenderPointCloud(entity);
            auto cloud = entity.GetCloud();
            ShowSuccess(tr("Loaded point cloud: %1 (%2 points)")
                           .arg(QString::fromStdString(entity.GetName()))
                           .arg(cloud->points.size()));
        } catch (const std::bad_variant_access&) {
            ShowError(tr("Unexpected error: result is not a point cloud entity"));
        }
    } catch (const std::exception& e) {
        ShowError(tr("Failed to load point cloud file:\n%1").arg(QString::fromStdString(e.what())));
    }
}

void MainWindow::OnRenderingComplete(int actorCount)
{
    statusBar_->showMessage(tr("Rendered %1 object(s)").arg(actorCount));
}

void MainWindow::OnViewerError(const QString& errorMessage)
{
    ShowError(errorMessage);
}

void MainWindow::ShowError(const QString& message)
{
    statusBar_->showMessage(tr("Error"), 5000);
    QMessageBox::critical(this, tr("Error"), message);
}

void MainWindow::ShowSuccess(const QString& message)
{
    statusBar_->showMessage(message, 10000);
}

void MainWindow::closeEvent(QCloseEvent* event)
{
    event->accept();
}

void MainWindow::CreateToolbar()
{
    QToolBar* toolbar = addToolBar(tr("Interaction"));

    // Move mode toggle
    toolbar->addAction(moveModeAction_);

    toolbar->addSeparator();

    // Axis constraint combo box
    QLabel* axisLabel = new QLabel(tr(" Axis:"), this);
    toolbar->addWidget(axisLabel);

    QComboBox* axisCombo = new QComboBox(this);
    axisCombo->addItem(tr("View Plane"), static_cast<int>(AxisConstraint::ViewPlane));
    axisCombo->addItem(tr("X"), static_cast<int>(AxisConstraint::X));
    axisCombo->addItem(tr("Y"), static_cast<int>(AxisConstraint::Y));
    axisCombo->addItem(tr("Z"), static_cast<int>(AxisConstraint::Z));
    axisCombo->addItem(tr("Free"), static_cast<int>(AxisConstraint::Free));
    axisCombo->setCurrentIndex(0);
    connect(axisCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &MainWindow::onAxisConstraintChanged);
    toolbar->addWidget(axisCombo);

    toolbar->addSeparator();

    // Snap checkbox
    QCheckBox* snapCheck = new QCheckBox(tr("Snap"), this);
    snapCheck->setChecked(false);
    connect(snapCheck, &QCheckBox::toggled, this, &MainWindow::onSnapToggled);
    toolbar->addWidget(snapCheck);

    // Snap step spinbox
    QDoubleSpinBox* snapStep = new QDoubleSpinBox(this);
    snapStep->setRange(0.1, 100.0);
    snapStep->setValue(0.5);
    snapStep->setSuffix(tr(" mm"));
    snapStep->setMaximumWidth(80);
    snapStep->setEnabled(false);
    connect(snapStep, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, &MainWindow::onSnapStepChanged);
    connect(snapCheck, &QCheckBox::toggled, snapStep, &QDoubleSpinBox::setEnabled);
    toolbar->addWidget(snapStep);

    toolbar->addSeparator();

    // Undo/Redo buttons
    toolbar->addAction(undoAction_);
    toolbar->addAction(redoAction_);
}

void MainWindow::onToggleMoveMode()
{
    bool checked = moveModeAction_->isChecked();
    if (checked) {
        interactionStateMachine_->SetMode(InteractionMode::Move);
        // Disable VTK camera control so we can handle mouse for dragging
        viewerWidget_->SetInteractorEnabled(false);
        statusBar_->showMessage(tr("Move mode: ON - Click and drag to move objects"));
    } else {
        interactionStateMachine_->SetMode(InteractionMode::Navigate);
        // Re-enable VTK camera control
        viewerWidget_->SetInteractorEnabled(true);
        statusBar_->showMessage(tr("Move mode: OFF"));
    }
}

void MainWindow::onAxisConstraintChanged(int index)
{
    QComboBox* combo = qobject_cast<QComboBox*>(sender());
    if (combo) {
        AxisConstraint constraint = static_cast<AxisConstraint>(combo->itemData(index).toInt());
        dragHandler_->SetAxisConstraint(constraint);
        interactionStateMachine_->SetAxisConstraint(constraint);

        QString modeName;
        switch (constraint) {
            case AxisConstraint::X: modeName = "X"; break;
            case AxisConstraint::Y: modeName = "Y"; break;
            case AxisConstraint::Z: modeName = "Z"; break;
            case AxisConstraint::ViewPlane: modeName = "View Plane"; break;
            case AxisConstraint::Free: modeName = "Free"; break;
            default: modeName = "Unknown"; break;
        }
        statusBar_->showMessage(tr("Axis constraint: %1").arg(modeName));
    }
}

void MainWindow::onSnapToggled(bool checked)
{
    dragHandler_->SetSnapEnabled(checked);
    statusBar_->showMessage(checked ? tr("Snap: ON") : tr("Snap: OFF"));
}

void MainWindow::onSnapStepChanged(double value)
{
    dragHandler_->SetSnapStep(value);
    statusBar_->showMessage(tr("Snap step: %1 mm").arg(value));
}

void MainWindow::onUndo()
{
    if (commandManager_->CanUndo()) {
        commandManager_->Undo();
        statusBar_->showMessage(tr("Undo"));
    }
}

void MainWindow::onRedo()
{
    if (commandManager_->CanRedo()) {
        commandManager_->Redo();
        statusBar_->showMessage(tr("Redo"));
    }
}

void MainWindow::OnMousePressed(QMouseEvent* event)
{
    qDebug() << "MousePressed: button=" << event->button() << "x=" << event->x() << "y=" << event->y();

    // Only handle left mouse button
    if (event->button() != Qt::LeftButton) {
        qDebug() << "Not left button, ignoring";
        return;
    }

    qDebug() << "In move mode:" << interactionStateMachine_->IsInMode(InteractionMode::Move);

    // Get world position for picking
    double worldPos[3];
    bool hasWorldPos = viewerWidget_->GetWorldPosition(event->x(), event->y(), worldPos);
    qDebug() << "WorldPos: has=" << hasWorldPos << "pos=" << worldPos[0] << worldPos[1] << worldPos[2];

    // Try to pick an actor
    vtkActor* pickedActor = viewerWidget_->PickActor(event->x(), event->y());
    qDebug() << "Picked actor:" << (pickedActor ? "yes" : "no");

    // Debug: show picking result
    QString debugMsg = QString("Pick: actor=%1, worldPos=%2,%3,%4")
        .arg(pickedActor ? "yes" : "no")
        .arg(hasWorldPos ? QString::number(worldPos[0], 'f', 1) : "n/a")
        .arg(hasWorldPos ? QString::number(worldPos[1], 'f', 1) : "n/a")
        .arg(hasWorldPos ? QString::number(worldPos[2], 'f', 1) : "n/a");
    statusBar_->showMessage(debugMsg, 3000);

    if (interactionStateMachine_->IsInMode(InteractionMode::Move)) {
        // In move mode, if we picked an actor, start dragging
        if (pickedActor && hasWorldPos) {
            // Use actor's property pointer as a simple entity ID
            // In a full implementation, we'd map this to a proper entity ID
            std::string entityId = "entity-" + std::to_string(reinterpret_cast<uint64_t>(pickedActor));

            // Select the entity
            selectionService_->ClearSelection();
            selectionService_->Select(entityId);

            // Start drag with world position
            Eigen::Vector3d startPoint(worldPos[0], worldPos[1], worldPos[2]);
            Eigen::Vector3d currentPoint = startPoint;

            dragHandler_->StartDrag(entityId, startPoint, currentPoint);
            qDebug() << "Started drag for entity:" << QString::fromStdString(entityId);
            statusBar_->showMessage(tr("Dragging..."));
        } else {
            statusBar_->showMessage(tr("Click on an object to move"));
        }
    } else {
        // In navigate/select mode, select the picked actor
        if (pickedActor) {
            std::string entityId = "entity-" + std::to_string(reinterpret_cast<uint64_t>(pickedActor));
            selectionService_->ClearSelection();
            selectionService_->Select(entityId);
            statusBar_->showMessage(tr("Selected: %1").arg(QString::fromStdString(entityId)));
        }
    }
}

void MainWindow::OnMouseMoved(QMouseEvent* event)
{
    if (!dragHandler_->IsDragging()) {
        return;
    }

    // Get world position from VTK
    double worldPos[3];
    if (viewerWidget_->GetWorldPosition(event->x(), event->y(), worldPos)) {
        Eigen::Vector3d currentPoint(worldPos[0], worldPos[1], worldPos[2]);
        dragHandler_->UpdateDrag(currentPoint);
    }

    // Force render
    viewerWidget_->update();
}

void MainWindow::OnMouseReleased(QMouseEvent* event)
{
    if (event->button() != Qt::LeftButton) {
        return;
    }

    if (!dragHandler_->IsDragging()) {
        return;
    }

    // Get final world position
    double worldPos[3];
    if (viewerWidget_->GetWorldPosition(event->x(), event->y(), worldPos)) {
        Eigen::Vector3d endPoint(worldPos[0], worldPos[1], worldPos[2]);

        // Update the handler with final position before ending
        dragHandler_->UpdateDrag(endPoint);
    }

    // End drag and commit
    bool success = dragHandler_->EndDrag();

    if (success) {
        statusBar_->showMessage(tr("Move completed"));

        // Update undo/redo state
        undoAction_->setEnabled(commandManager_->CanUndo());
        redoAction_->setEnabled(commandManager_->CanRedo());

        // Force render
        viewerWidget_->update();
    } else {
        statusBar_->showMessage(tr("Move cancelled"));
    }
}

Eigen::Vector3d MainWindow::MouseTo3DPoint(QMouseEvent* event) const
{
    // Simple implementation: map mouse position to a plane at z=0
    // In a full implementation, we would use VTK's picker to get actual 3D coordinates

    QWidget* widget = viewerWidget_;
    int width = widget->width();
    int height = widget->height();

    // Normalize mouse position to [-1, 1]
    double x = 2.0 * event->x() / width - 1.0;
    double y = 1.0 - 2.0 * event->y() / height;

    // Scale to world coordinates (simple approximation)
    // This would need proper camera/ray casting for accurate 3D positioning
    double scale = 100.0;  // Approximate world scale

    return Eigen::Vector3d(x * scale, y * scale, 0.0);
}
