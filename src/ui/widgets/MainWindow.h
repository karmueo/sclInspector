/**
 * @file MainWindow.h
 * @brief Main window class for sclInspector application
 */

#ifndef MAIN_WINDOW_H
#define MAIN_WINDOW_H

#include <QMainWindow>
#include <QMenuBar>
#include <QMenu>
#include <QAction>
#include <QStatusBar>
#include <QMessageBox>
#include <QFileDialog>
#include <QString>
#include <memory>

// Forward declarations
class ImportService;
class ViewerWidget;

/**
 * @class MainWindow
 * @brief Main application window
 */
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    /**
     * @brief Constructor
     * @param parent Parent widget
     */
    explicit MainWindow(QWidget* parent = nullptr);

    /**
     * @brief Destructor
     */
    ~MainWindow() override;

protected:
    /**
     * @brief Override close event
     * @param event Close event
     */
    void closeEvent(QCloseEvent* event) override;

private slots:
    /**
     * @brief Slot for opening CAD file
     */
    void onOpenCadFile();

    /**
     * @brief Slot for opening point cloud file
     */
    void onOpenPointCloudFile();

    /**
     * @brief Slot for clearing viewer
     */
    void onClear();

    /**
     * @brief Slot for resetting camera
     */
    void onResetCamera();

    /**
     * @brief Slot for wireframe toggle
     * @param checked Wireframe enabled
     */
    void onWireframeToggled(bool checked);

    /**
     * @brief Slot for exiting application
     */
    void onExit();

    /**
     * @brief Slot for showing about dialog
     */
    void onAbout();

    /**
     * @brief Slot for rendering complete
     * @param actorCount Number of rendered actors
     */
    void OnRenderingComplete(int actorCount);

    /**
     * @brief Slot for viewer error
     * @param errorMessage Error message
     */
    void OnViewerError(const QString& errorMessage);

private:
    /**
     * @brief Initialize the UI components
     */
    void InitUI();

    /**
     * @brief Create the menu bar
     */
    void CreateMenuBar();

    /**
     * @brief Create the status bar
     */
    void CreateStatusBar();

    /**
     * @brief Import a CAD file
     * @param filePath Path to the CAD file
     */
    void ImportCadFile(const QString& filePath);

    /**
     * @brief Import a point cloud file
     * @param filePath Path to the point cloud file
     */
    void ImportPointCloudFile(const QString& filePath);

    /**
     * @brief Show error message
     * @param message Error message
     */
    void ShowError(const QString& message);

    /**
     * @brief Show success message
     * @param message Success message
     */
    void ShowSuccess(const QString& message);

    // Menu actions
    QAction* openCadAction_ = nullptr;
    QAction* openPointCloudAction_ = nullptr;
    QAction* clearAction_ = nullptr;
    QAction* resetCameraAction_ = nullptr;
    QAction* wireframeAction_ = nullptr;
    QAction* exitAction_ = nullptr;
    QAction* aboutAction_ = nullptr;

    // Status bar
    QStatusBar* statusBar_ = nullptr;

    // Viewer widget
    ViewerWidget* viewerWidget_ = nullptr;

    // Import service
    std::unique_ptr<ImportService> importService_;
};

#endif // MAIN_WINDOW_H
