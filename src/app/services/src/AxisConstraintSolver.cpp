/**
 * @file AxisConstraintSolver.cpp
 * @brief Implementation of AxisConstraintSolver
 */

#include <AxisConstraintSolver.h>

AxisConstraintSolver::AxisConstraintSolver()
    : viewPlaneNormal_(Eigen::Vector3d::UnitZ())
{
}

Eigen::Vector3d AxisConstraintSolver::Apply(
    const Eigen::Vector3d& delta,
    AxisConstraint constraint,
    const Eigen::Vector3d& viewPlaneNormal)
{
    switch (constraint) {
        case AxisConstraint::X:
            return Eigen::Vector3d(delta.x(), 0.0, 0.0);

        case AxisConstraint::Y:
            return Eigen::Vector3d(0.0, delta.y(), 0.0);

        case AxisConstraint::Z:
            return Eigen::Vector3d(0.0, 0.0, delta.z());

        case AxisConstraint::ViewPlane: {
            // Project onto view plane (remove component perpendicular to view plane)
            Eigen::Vector3d normal = viewPlaneNormal;
            if (normal.norm() < 1e-10) {
                normal = viewPlaneNormal_;
            }
            normal.normalize();

            // Remove normal component: v_parallel = v - (v·n) * n
            double dot = delta.dot(normal);
            return delta - dot * normal;
        }

        case AxisConstraint::Free:
        case AxisConstraint::None:
        default:
            return delta;
    }
}

void AxisConstraintSolver::SetCamera(
    const Eigen::Vector3d& /*cameraPosition*/,
    const Eigen::Vector3d& cameraForward)
{
    // View plane normal is opposite to camera forward direction
    viewPlaneNormal_ = -cameraForward.normalized();
}

Eigen::Vector3d AxisConstraintSolver::GetViewPlaneNormal() const
{
    return viewPlaneNormal_;
}

void AxisConstraintSolver::SetViewPlaneNormal(const Eigen::Vector3d& normal)
{
    viewPlaneNormal_ = normal.normalized();
}
