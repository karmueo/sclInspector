/**
 * @file InteractionStateMachine.h
 * @brief State machine for managing interaction modes
 */

#ifndef INTERACTION_STATE_MACHINE_H
#define INTERACTION_STATE_MACHINE_H

#include <functional>

/**
 * @enum InteractionMode
 * @brief Interaction mode types
 */
enum class InteractionMode {
    Navigate,  ///< Navigation mode (orbit, pan, zoom)
    Select,    ///< Selection mode
    Move       ///< Move/transform mode
};

/**
 * @enum AxisConstraint
 * @brief Axis constraint for move operations
 */
enum class AxisConstraint {
    None,       ///< Free movement
    X,          ///< Constrained to X axis
    Y,          ///< Constrained to Y axis
    Z,          ///< Constrained to Z axis
    ViewPlane,  ///< Constrained to view plane
    Free        ///< Free movement (alias for None)
};

/**
 * @struct MoveOptions
 * @brief Options for move mode
 */
struct MoveOptions {
    AxisConstraint constraint = AxisConstraint::ViewPlane;
    bool snapEnabled = false;
    double snapStepMm = 0.5;
};

/**
 * @class InteractionStateMachine
 * @brief Manages interaction modes and state transitions
 *
 * Provides functionality for:
 * - Mode switching (Navigate/Select/Move)
 * - Mode change callbacks
 * - Move options management (axis constraints, snap)
 */
class InteractionStateMachine
{
public:
    /**
     * @brief Type for mode changed callback
     */
    using ModeChangedCallback = std::function<void(InteractionMode mode)>;

    /**
     * @brief Default constructor
     */
    InteractionStateMachine();

    /**
     * @brief Destructor
     */
    ~InteractionStateMachine();

    /**
     * @brief Get current interaction mode
     * @return Current mode
     */
    InteractionMode GetCurrentMode() const;

    /**
     * @brief Set interaction mode
     * @param mode Mode to switch to
     * @return true if mode change successful
     */
    bool SetMode(InteractionMode mode);

    /**
     * @brief Check if currently in specific mode
     * @param mode Mode to check
     * @return true if in specified mode
     */
    bool IsInMode(InteractionMode mode) const;

    /**
     * @brief Set callback for mode changes
     * @param callback Function to call when mode changes
     */
    void SetModeChangedCallback(ModeChangedCallback callback);

    /**
     * @brief Get axis constraint
     * @return Current axis constraint
     */
    AxisConstraint GetAxisConstraint() const;

    /**
     * @brief Set axis constraint
     * @param constraint Axis constraint to set
     */
    void SetAxisConstraint(AxisConstraint constraint);

    /**
     * @brief Check if snap is enabled
     * @return true if snap is enabled
     */
    bool IsSnapEnabled() const;

    /**
     * @brief Set snap enabled
     * @param enabled true to enable snap
     */
    void SetSnapEnabled(bool enabled);

    /**
     * @brief Get snap step in mm
     * @return Snap step
     */
    double GetSnapStep() const;

    /**
     * @brief Set snap step
     * @param step Snap step in mm
     */
    void SetSnapStep(double step);

    /**
     * @brief Get move options
     * @return Current move options
     */
    MoveOptions GetMoveOptions() const;

    /**
     * @brief Set move options
     * @param options Move options to set
     */
    void SetMoveOptions(const MoveOptions& options);

private:
    /**
     * @brief Notify observers of mode change
     * @param mode New mode
     */
    void NotifyModeChanged(InteractionMode mode);

    InteractionMode currentMode_;       ///< Current interaction mode
    AxisConstraint axisConstraint_;    ///< Current axis constraint
    bool snapEnabled_;                 ///< Snap enabled flag
    double snapStep_;                  ///< Snap step in mm
    MoveOptions moveOptions_;           ///< Move options
    ModeChangedCallback callback_;     ///< Mode change callback
};

#endif // INTERACTION_STATE_MACHINE_H
