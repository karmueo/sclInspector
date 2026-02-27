/**
 * @file SnapCalculator.h
 * @brief Calculator for snap-to-grid functionality
 */

#ifndef SNAP_CALCULATOR_H
#define SNAP_CALCULATOR_H

#include <cmath>
#include <Eigen/Dense>

/**
 * @class SnapCalculator
 * @brief Handles snap-to-grid calculations
 *
 * Snaps movement deltas to a grid with configurable step size.
 */
class SnapCalculator
{
public:
    /**
     * @brief Default constructor
     */
    SnapCalculator();

    /**
     * @brief Set snap step size
     * @param step Step size in mm
     */
    void SetStep(double step);

    /**
     * @brief Get snap step size
     * @return Step size
     */
    double GetStep() const;

    /**
     * @brief Enable/disable snap
     * @param enabled True to enable
     */
    void SetEnabled(bool enabled);

    /**
     * @brief Check if snap is enabled
     * @return True if enabled
     */
    bool IsEnabled() const;

    /**
     * @brief Snap a value to the grid
     * @param value Input value
     * @return Snapped value
     */
    double Snap(double value) const;

    /**
     * @brief Snap a 3D vector to the grid
     * @param vector Input vector
     * @return Snapped vector
     */
    Eigen::Vector3d Snap(const Eigen::Vector3d& vector) const;

    /**
     * @brief Snap a delta (difference) to the grid
     * @param current Current position
     * @param delta Proposed delta
     * @return Snapped delta that aligns to grid
     */
    Eigen::Vector3d SnapDelta(const Eigen::Vector3d& current, const Eigen::Vector3d& delta) const;

private:
    double step_;      ///< Snap step size
    bool enabled_;    ///< Snap enabled flag
};

#endif // SNAP_CALCULATOR_H
