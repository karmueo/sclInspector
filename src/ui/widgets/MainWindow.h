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
#include <QMouseEvent>
#include <memory>
#include <Eigen/Dense>

// Forward declarations
class ImportService;
class ViewerWidget;
class CommandManager;
class SelectionService;
class TransformService;
class InteractionStateMachine;
class DragInteractionHandler;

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

    // Interaction slots
    /**
     * @brief Slot for toggling move mode
     */
    void onToggleMoveMode();

    /**
     * @brief Slot for axis constraint changed
     * @param index Combo box index
     */
    void onAxisConstraintChanged(int index);

    /**
     * @brief Slot for snap toggled
     * @param checked Snap enabled
     */
    void onSnapToggled(bool checked);

    /**
     * @brief Slot for snap step changed
     * @param value Snap step value
     */
    void onSnapStepChanged(double value);

    /**
     * @brief Slot for undo action
     */
    void onUndo();

    /**
     * @brief Slot for redo action
     */
    void onRedo();

    /**
     * @brief Slot for mouse pressed
     * @param event Mouse event
     */
    void OnMousePressed(QMouseEvent* event);

    /**
     * @brief Slot for mouse moved
     * @param event Mouse event
     */
    void OnMouseMoved(QMouseEvent* event);

    /**
     * @brief Slot for mouse released
     * @param event Mouse event
     */
    void OnMouseReleased(QMouseEvent* event);

    /**
     * @brief Convert mouse position to 3D point
     * @param event Mouse event
     * @return 3D point
     */
    Eigen::Vector3d MouseTo3DPoint(QMouseEvent* event) const;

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
     * @brief Create the toolbar
     */
    void CreateToolbar();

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

    // Interaction services
    std::unique_ptr<CommandManager> commandManager_;
    std::unique_ptr<SelectionService> selectionService_;
    std::unique_ptr<TransformService> transformService_;
    std::unique_ptr<InteractionStateMachine> interactionStateMachine_;
    std::unique_ptr<DragInteractionHandler> dragHandler_;

    // Interaction menu actions
    QAction* moveModeAction_ = nullptr;
    QAction* undoAction_ = nullptr;
    QAction* redoAction_ = nullptr;
};

#endif // MAIN_WINDOW_H
