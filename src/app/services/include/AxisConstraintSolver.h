/**
 * @file AxisConstraintSolver.h
 * @brief Solver for axis constraints during move operations
 */

#ifndef AXIS_CONSTRAINT_SOLVER_H
#define AXIS_CONSTRAINT_SOLVER_H

#include <Eigen/Dense>
#include <InteractionStateMachine.h>

/**
 * @class AxisConstraintSolver
 * @brief Applies axis constraints to movement deltas
 *
 * Converts free movement into constrained movement based on:
 * - AxisConstraint (X, Y, Z, ViewPlane, Free)
 * - View camera orientation
 */
class AxisConstraintSolver
{
public:
    /**
     * @brief Default constructor
     */
    AxisConstraintSolver();

    /**
     * @brief Apply constraint to a movement delta
     * @param delta Input delta (translation in world space)
     * @param constraint Constraint type
     * @param viewPlaneNormal Camera view plane normal (for ViewPlane constraint)
     * @return Constrained delta
     */
    Eigen::Vector3d Apply(
        const Eigen::Vector3d& delta,
        AxisConstraint constraint,
        const Eigen::Vector3d& viewPlaneNormal = Eigen::Vector3d::UnitZ());

    /**
     * @brief Set view camera orientation
     * @param cameraPosition Camera position
     * @param cameraForward Camera forward direction
     */
    void SetCamera(
        const Eigen::Vector3d& cameraPosition,
        const Eigen::Vector3d& cameraForward);

    /**
     * @brief Get view plane normal
     * @return View plane normal
     */
    Eigen::Vector3d GetViewPlaneNormal() const;

    /**
     * @brief Set view plane normal manually
     * @param normal View plane normal
     */
    void SetViewPlaneNormal(const Eigen::Vector3d& normal);

private:
    Eigen::Vector3d viewPlaneNormal_;  ///< Current view plane normal
};

#endif // AXIS_CONSTRAINT_SOLVER_H
