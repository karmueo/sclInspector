/**
 * @file MainWindow.cpp
 * @brief Implementation of MainWindow class
 */

#include "MainWindow.h"
#include "ViewerWidget.h"
#include <ImportService.h>
#include <CadEntity.h>
#include <PointCloudEntity.h>

#include <QApplication>
#include <QCloseEvent>
#include <QLabel>
#include <QVariant>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
    , importService_(std::make_unique<ImportService>())
{
    setWindowTitle("sclInspector - Industrial 3D Metrology");
    setMinimumSize(800, 600);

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

    // Help menu
    QMenu* helpMenu = menuBar()->addMenu(tr("&Help"));

    // About action
    aboutAction_ = new QAction(tr("&About"), this);
    aboutAction_->setStatusTip(tr("Show application information"));
    connect(aboutAction_, &QAction::triggered, this, &MainWindow::onAbout);
    helpMenu->addAction(aboutAction_);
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
